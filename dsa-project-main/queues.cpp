// queues.cpp
// Queue-Based Scheduling Engine — Section 2.3
//
// Implements four queues (Q1–Q4) described in Section 2.3.2:
//
//   Q1 routineQueue      FIFO — normal sensor updates, non-urgent
//   Q2 surveillanceQueue FIFO — frequent updates from sensitive zones
//   Q3 emergencyQueue    Priority — danger events processed by urgency, not arrival order
//   Q4 decisionQueue     FIFO — multi-factor tasks (temp+smoke+wind combined)
//
// Processing order when processTasks() is called:
//   Q3 (emergency) first → Q2 (surveillance) → Q4 (decision) → Q1 (routine)
//   This matches "priority switching" described in Section 2.3.3.
//
// All tasks carry a fully populated SensorReading so downstream modules
// (trees, graphs) have the data they need without going back to the arrays layer.

#include <iostream>
#include <iomanip>
#include <string>
#include "queues.h"

using namespace std;

// ─── Global queue instances (one per spec queue) ─────────────────────────────

static TaskQueue         routineQueue;       // Q1
static TaskQueue         surveillanceQueue;  // Q2
static PriorityTaskQueue emergencyQueue;     // Q3
static TaskQueue         decisionQueue;      // Q4

// This flag is checked by processTasks() before dequeuing anything.
static bool systemPaused = false;

// ─── Auto-increment task ID counter ──────────────────────────────────────────
static int nextTaskID = 1;

// ─── Helper: build a zero-initialised Task ────────────────────────────────────
// Bug fix: Task.data (SensorReading) fields were never zero-initialised in any
// menu function, causing garbage values to appear in displayQueue output.
// Every menu function now calls makeTask() to get a clean starting point.
static Task makeTask() {
    Task t;
    t.taskID          = nextTaskID++;
    t.priority        = 0;
    t.type            = "";
    t.data.zoneID     = 0;
    t.data.temperature = 0.0f;
    t.data.smoke      = 0.0f;
    t.data.humidity   = 0.0f;
    t.data.windSpeed  = 0.0f;
    t.data.timestamp  = 0;
    return t;
}

// ─── System initialisation ────────────────────────────────────────────────────

// initializeTaskSystem()
// Resets all four queues to empty state and resets the pause flag.
// Must be called once from main() before the menu loop.
// Time complexity: O(1) — only sets a few integer fields
void initializeTaskSystem() {
    initializeQueue(routineQueue);
    initializeQueue(surveillanceQueue);
    initializePriorityQueue(emergencyQueue);
    initializeQueue(decisionQueue);
    systemPaused = false;
    nextTaskID   = 1;
    cout << "  [Queues] Task system initialised: Q1 Q2 Q3 Q4 ready.\n";
}

// FIFO QUEUE OPERATIONS
// Time complexity: O(1)
void initializeQueue(TaskQueue &q) {
    q.front = 0;
    q.rear  = -1;
    q.count = 0;
}

// isQueueFull() — O(1)
bool isQueueFull(TaskQueue &q) {
    return q.count == QUEUE_CAPACITY;
}

// isQueueEmpty() — O(1)
bool isQueueEmpty(TaskQueue &q) {
    return q.count == 0;
}

// enqueue()
// Adds a task at the rear of the circular buffer.
// rear advances with wrap-around modulo QUEUE_CAPACITY.
// Time complexity: O(1)
void enqueue(TaskQueue &q, Task t) {
    if (isQueueFull(q)) {
        cout << "  [Queue] Overflow — queue is at capacity (" << QUEUE_CAPACITY << ").\n";
        return;
    }
    // Advance rear with wrap-around to implement circular
    q.rear           = (q.rear + 1) % QUEUE_CAPACITY;
    q.tasks[q.rear]  = t;
    q.count++;
}

// dequeue()
// Removes and returns the task at the front of the circular buffer.
// front advances with wrap-around modulo QUEUE_CAPACITY.
// Returns a sentinel task (taskID = -1) if the queue is empty.
// Time complexity: O(1)
Task dequeue(TaskQueue &q) {
    Task sentinel = makeTask();
    sentinel.taskID = -1;   // caller checks taskID == -1 to detect underflow

    if (isQueueEmpty(q)) {
        cout << "  [Queue] Underflow — queue is empty.\n";
        return sentinel;
    }
    Task temp = q.tasks[q.front];
    q.front   = (q.front + 1) % QUEUE_CAPACITY;
    q.count--;
    return temp;
}

// displayQueue()
// Traverses the circular buffer from front to rear and prints each task.
// Time complexity: O(n) — one pass over count elements
void displayQueue(const char* label, TaskQueue &q) {
    cout << "\n  ── " << label << " [count=" << q.count
         << "/" << QUEUE_CAPACITY << "] ──\n";

    if (isQueueEmpty(q)) {
        cout << "  (empty)\n";
        return;
    }

    // Walk from front forward using modulo arithmetic (circular buffer traversal)
    int index = q.front;
    for (int i = 0; i < q.count; i++) {
        const Task& t = q.tasks[index];
        cout << "  [" << setw(2) << i << "] "
             << "ID=" << setw(4) << t.taskID
             << "  Pri=" << setw(3) << t.priority
             << "  Type=" << setw(14) << t.type
             << "  Zone=" << setw(2) << t.data.zoneID
             << "  Temp=" << fixed << setprecision(1) << setw(6) << t.data.temperature
             << "C  Smoke=" << setw(5) << t.data.smoke
             << "  Hum=" << setw(5) << t.data.humidity << "%\n";
        index = (index + 1) % QUEUE_CAPACITY;
    }
}

// PRIORITY QUEUE OPERATIONS
// initializePriorityQueue() — O(1)
void initializePriorityQueue(PriorityTaskQueue &pq) {
    pq.count = 0;
}

// isPriorityQueueFull() — O(1)
bool isPriorityQueueFull(PriorityTaskQueue &pq) {
    return pq.count == QUEUE_CAPACITY;
}

// isPriorityQueueEmpty() — O(1)
bool isPriorityQueueEmpty(PriorityTaskQueue &pq) {
    return pq.count == 0;
}

// enqueuePriority()
// Inserts a task so the array stays sorted descending by priority.
// Uses insertion sort: shift existing tasks with LOWER priority one slot to
// the right until we find the correct insertion point.
//
// Invariant maintained: tasks[0] always has the highest priority.
// Equal-priority tasks: new task is placed AFTER existing ones with the same
// priority, preserving FIFO ordering within the same priority level.
//
// Time complexity: O(n) — up to n shifts in the worst case
void enqueuePriority(PriorityTaskQueue &pq, Task t) {
    if (isPriorityQueueFull(pq)) {
        cout << "  [PriorityQueue] Full — cannot add task (capacity=" << QUEUE_CAPACITY << ").\n";
        return;
    }

    // Find insertion point: scan from the back.
    // Shift elements with strictly lower priority to the right.
    // Stop at equal-priority elements (new task goes after them — FIFO within tier).
    int i = pq.count - 1;
    while (i >= 0 && pq.tasks[i].priority < t.priority) {
        pq.tasks[i + 1] = pq.tasks[i];
        i--;
    }
    pq.tasks[i + 1] = t;
    pq.count++;
}

// dequeuePriority()
// Removes and returns tasks[0] (highest priority).
// Shifts all remaining tasks one slot to the left to close the gap.
// Returns sentinel (taskID = -1) if queue is empty.
//
// Time complexity: O(n) — shift after removal
// Note: O(n) dequeue is acceptable here because emergency queues are small and
//       correctness of priority ordering matters more than constant-factor speed.
Task dequeuePriority(PriorityTaskQueue &pq) {
    Task sentinel = makeTask();
    sentinel.taskID = -1;

    if (isPriorityQueueEmpty(pq)) {
        cout << "  [PriorityQueue] Empty — nothing to process.\n";
        return sentinel;
    }

    Task temp = pq.tasks[0];   // highest-priority task is always at index 0

    // Shift remaining tasks left to fill the gap — O(n)
    for (int i = 1; i < pq.count; i++)
        pq.tasks[i - 1] = pq.tasks[i];

    pq.count--;
    return temp;
}

// displayPriorityQueue()
// Prints all tasks in priority order (index 0 = next to be processed).
// Time complexity: O(n)
void displayPriorityQueue(const char* label, PriorityTaskQueue &pq) {
    cout << "\n  ── " << label << " [count=" << pq.count
         << "/" << QUEUE_CAPACITY << "] (sorted by priority, highest first) ──\n";

    if (isPriorityQueueEmpty(pq)) {
        cout << "  (empty)\n";
        return;
    }

    for (int i = 0; i < pq.count; i++) {
        const Task& t = pq.tasks[i];
        cout << "  [" << setw(2) << i << "] "
             << "ID=" << setw(4) << t.taskID
             << "  Pri=" << setw(3) << t.priority
             << "  Type=" << setw(14) << t.type
             << "  Zone=" << setw(2) << t.data.zoneID
             << "  Temp=" << fixed << setprecision(1) << setw(6) << t.data.temperature
             << "C  Smoke=" << setw(5) << t.data.smoke
             << "  Hum=" << setw(5) << t.data.humidity << "%\n";
    }
}

// ═══════════════════════════════════════════════════════════════════════════════
// MENU 5 FUNCTIONS
// ═══════════════════════════════════════════════════════════════════════════════

// addRoutineTask() — Menu 5.1
// Adds a task to Q1 (routine monitoring queue).
// Bug fix: now collects full SensorReading so Task.data is never uninitialised.
// Priority is fixed at 1 (lowest tier — normal background monitoring).
// Time complexity: O(1) — single enqueue
void addRoutineTask() {
    cout << "\n  --- Add Routine Task (Q1) ---\n";
    cout << "  Routine tasks represent normal sensor updates from non-urgent zones.\n\n";

    Task t = makeTask();
    t.priority = 1;
    t.type     = "Routine";

    cout << "  Zone ID (0-" << NUM_ZONES-1 << "): ";
    cin  >> t.data.zoneID;
    if (t.data.zoneID < 0 || t.data.zoneID >= NUM_ZONES) {
        cout << "  Invalid zone ID.\n"; return;
    }
    cout << "  Temperature (C): ";   cin >> t.data.temperature;
    cout << "  Smoke level (0-100): "; cin >> t.data.smoke;
    cout << "  Humidity (%): ";      cin >> t.data.humidity;
    cout << "  Wind speed (m/s): ";  cin >> t.data.windSpeed;
    t.data.timestamp = t.taskID;

    enqueue(routineQueue, t);   // O(1)

    cout << "\n  Routine task #" << t.taskID << " added to Q1."
         << " Q1 now has " << routineQueue.count << " task(s).\n";
}

// addSurveillanceTask() — Menu 5.2
// Adds a task to Q2 (continuous surveillance queue).
// Bug fix: now collects full SensorReading.
// Priority is fixed at 2 (mid tier — sensitive zone monitoring).
// Time complexity: O(1)
void addSurveillanceTask() {
    cout << "\n  --- Add Surveillance Task (Q2) ---\n";
    cout << "  Surveillance tasks track frequently-updating sensitive zones.\n\n";

    Task t = makeTask();
    t.priority = 2;
    t.type     = "Surveillance";

    cout << "  Zone ID (0-" << NUM_ZONES-1 << "): ";
    cin  >> t.data.zoneID;
    if (t.data.zoneID < 0 || t.data.zoneID >= NUM_ZONES) {
        cout << "  Invalid zone ID.\n"; return;
    }
    cout << "  Temperature (C): ";   cin >> t.data.temperature;
    cout << "  Smoke level (0-100): "; cin >> t.data.smoke;
    cout << "  Humidity (%): ";      cin >> t.data.humidity;
    cout << "  Wind speed (m/s): ";  cin >> t.data.windSpeed;
    t.data.timestamp = t.taskID;

    enqueue(surveillanceQueue, t);  // O(1)

    cout << "\n  Surveillance task #" << t.taskID << " added to Q2."
         << " Q2 now has " << surveillanceQueue.count << " task(s).\n";
}

// addEmergencyTask() — Menu 5.3
// Adds a task to Q3 (priority emergency queue).
// Bug fix: now collects full SensorReading (the fire/smoke values that triggered
// the emergency) alongside the user-supplied priority level.
// Time complexity: O(n) — enqueuePriority uses insertion sort
void addEmergencyTask() {
    cout << "\n  --- Add Emergency Task (Q3) ---\n";
    cout << "  Emergency tasks are sorted by priority — highest processed first.\n\n";

    Task t = makeTask();
    t.type = "Emergency";

    cout << "  Zone ID (0-" << NUM_ZONES-1 << "): ";
    cin  >> t.data.zoneID;
    if (t.data.zoneID < 0 || t.data.zoneID >= NUM_ZONES) {
        cout << "  Invalid zone ID.\n"; return;
    }
    cout << "  Temperature (C): ";   cin >> t.data.temperature;
    cout << "  Smoke level (0-100): "; cin >> t.data.smoke;
    cout << "  Humidity (%): ";      cin >> t.data.humidity;
    cout << "  Wind speed (m/s): ";  cin >> t.data.windSpeed;
    t.data.timestamp = t.taskID;

    cout << "  Priority level (1=low, 100=critical): ";
    cin  >> t.priority;
    if (t.priority < 1)   t.priority = 1;
    if (t.priority > 100) t.priority = 100;

    enqueuePriority(emergencyQueue, t);   // O(n) insertion sort

    cout << "\n  Emergency task #" << t.taskID << " (priority=" << t.priority
         << ") added to Q3. Q3 now has " << emergencyQueue.count << " task(s).\n";
}

// addDecisionTask() — Menu 5.4 (Q4 — was entirely missing)
// Adds a task to Q4 (multi-factor decision queue).
// Q4 tasks require ALL three inputs (temperature + smoke + wind) to be collected
// before a combined decision can be made — matching Section 2.3.2 Q4 description.
// Priority fixed at 2 (same tier as surveillance, processed after emergency).
// Time complexity: O(1)
void addDecisionTask() {
    cout << "\n  --- Add Multi-Factor Decision Task (Q4) ---\n";
    cout << "  Decision tasks combine temperature + smoke + wind for a joint decision.\n";
    cout << "  Example: Temp=45C AND Smoke=70 AND Wind=high => evacuation decision.\n\n";

    Task t = makeTask();
    t.priority = 2;
    t.type     = "Decision";

    cout << "  Zone ID (0-" << NUM_ZONES-1 << "): ";
    cin  >> t.data.zoneID;
    if (t.data.zoneID < 0 || t.data.zoneID >= NUM_ZONES) {
        cout << "  Invalid zone ID.\n"; return;
    }

    // All three factors are mandatory for Q4 — spec Section 2.3.2
    cout << "  Temperature (C)  [factor 1]: ";  cin >> t.data.temperature;
    cout << "  Smoke level 0-100 [factor 2]: ";  cin >> t.data.smoke;
    cout << "  Wind speed m/s   [factor 3]: ";  cin >> t.data.windSpeed;
    cout << "  Humidity (%): ";                   cin >> t.data.humidity;
    t.data.timestamp = t.taskID;

    // Compute a combined decision score using Section 2.4.1 formula
    // Score = w1*fire + w2*smoke_norm + w3*temp_norm
    float normFire  = (t.data.temperature > TEMP_FIRE_RISK)  ? 1.0f : 0.0f;
    float normSmoke = t.data.smoke       / SMOKE_MAX_LIMIT;
    float normTemp  = t.data.temperature / TEMP_MAX_LIMIT;
    float score     = W_FIRE * normFire + W_SMOKE * normSmoke + W_TEMP * normTemp;

    cout << "\n  Combined decision score: " << fixed << setprecision(2) << score;
    if (score > DECISION_THRESHOLD)
        cout << " > threshold (" << DECISION_THRESHOLD << ") — EMERGENCY action required.\n";
    else
        cout << " <= threshold (" << DECISION_THRESHOLD << ") — monitoring continues.\n";

    enqueue(decisionQueue, t);   // O(1)

    cout << "  Decision task #" << t.taskID << " added to Q4."
         << " Q4 now has " << decisionQueue.count << " task(s).\n";
}

// processTasks() — Menu 5.5
// Dequeues and processes one task following priority-switching order:
//   Q3 (emergency) → Q2 (surveillance) → Q4 (decision) → Q1 (routine)
// This implements the "priority switching" rule from Section 2.3.3.
//
// Bug fix: original version only showed taskID after dequeuing. Now shows full
// sensor data and the queue counts before and after to make state changes visible.
//
// Bug fix: original version had no pause check — now respects systemPaused flag.
//
// Time complexity:
//   Q3 dequeue: O(n) shift after removal
//   Q1/Q2/Q4 dequeue: O(1) circular buffer
void processTasks() {
    cout << "\n  --- Process Tasks (priority order: Q3 > Q2 > Q4 > Q1) ---\n";

    // Pause check — Section 2.3.3 "tasks temporarily paused"
    if (systemPaused) {
        cout << "  System is PAUSED. Resume with option 5.6 before processing.\n";
        return;
    }

    // Show queue sizes before processing
    cout << "  Queue status before:  Q1=" << routineQueue.count
         << "  Q2=" << surveillanceQueue.count
         << "  Q3=" << emergencyQueue.count
         << "  Q4=" << decisionQueue.count << "\n\n";

    Task processed;
    string sourceQueue;

    // Priority switching: Q3 first (emergency), then Q2, Q4, Q1
    if (!isPriorityQueueEmpty(emergencyQueue)) {
        processed   = dequeuePriority(emergencyQueue);   // O(n) shift
        sourceQueue = "Q3 Emergency";

    } else if (!isQueueEmpty(surveillanceQueue)) {
        processed   = dequeue(surveillanceQueue);         // O(1)
        sourceQueue = "Q2 Surveillance";

    } else if (!isQueueEmpty(decisionQueue)) {
        processed   = dequeue(decisionQueue);             // O(1)
        sourceQueue = "Q4 Decision";

    } else if (!isQueueEmpty(routineQueue)) {
        processed   = dequeue(routineQueue);              // O(1)
        sourceQueue = "Q1 Routine";

    } else {
        cout << "  All queues are empty. Nothing to process.\n";
        return;
    }

    // Print the task that was processed with full sensor data
    cout << "  [PROCESSED] from " << sourceQueue << "\n";
    cout << "  Task ID    : " << processed.taskID   << "\n";
    cout << "  Type       : " << processed.type     << "\n";
    cout << "  Priority   : " << processed.priority << "\n";
    cout << "  Zone       : " << processed.data.zoneID     << "\n";
    cout << "  Temperature: " << fixed << setprecision(1)
                              << processed.data.temperature << " C\n";
    cout << "  Smoke      : " << processed.data.smoke      << "\n";
    cout << "  Humidity   : " << processed.data.humidity   << " %\n";
    cout << "  Wind       : " << processed.data.windSpeed  << " m/s\n";

    // Show queue sizes after processing to make state change visible
    cout << "\n  Queue status after:   Q1=" << routineQueue.count
         << "  Q2=" << surveillanceQueue.count
         << "  Q3=" << emergencyQueue.count
         << "  Q4=" << decisionQueue.count << "\n";
}

// pauseResumeTasks() — Menu 5.6
// Bug fix: was a completely empty stub. Now toggles systemPaused flag.
// When paused, processTasks() refuses to dequeue anything.
// This simulates the "pause and resume" load-redistribution behaviour
// described in Scenario 4 (Section 4.4).
// Time complexity: O(1)
void pauseResumeTasks() {
    systemPaused = !systemPaused;

    if (systemPaused) {
        cout << "\n  System PAUSED. Task processing suspended.\n";
        cout << "  Pending tasks are preserved in their queues.\n";
        cout << "  Call this option again to resume.\n";
    } else {
        cout << "\n  System RESUMED. Task processing re-enabled.\n";
        cout << "  Queue status: Q1=" << routineQueue.count
             << "  Q2=" << surveillanceQueue.count
             << "  Q3=" << emergencyQueue.count
             << "  Q4=" << decisionQueue.count << "\n";
    }
}

// viewAllQueues() — Menu 5.7
// Displays the current contents of all four queues so the user can see
// the full system state without processing anything.
// Time complexity: O(n) per queue — O(4n) total
void viewAllQueues() {
    cout << "\n  === All Queue Contents ===\n";
    displayQueue("Q1 Routine",      routineQueue);
    displayQueue("Q2 Surveillance", surveillanceQueue);
    displayPriorityQueue("Q3 Emergency (sorted by priority)", emergencyQueue);
    displayQueue("Q4 Decision",     decisionQueue);

    int total = routineQueue.count + surveillanceQueue.count
              + emergencyQueue.count + decisionQueue.count;
    cout << "\n  Total pending tasks across all queues: " << total << "\n";
}

// ═══════════════════════════════════════════════════════════════════════════════
// MENU 4 HELPER
// ═══════════════════════════════════════════════════════════════════════════════

// priorityFireResponse() — called from Menu 4.3
// Injects a maximum-priority fire task directly into Q3.
// Bug fix: original version left task.data entirely uninitialised (garbage floats).
// Now prompts for the zone and uses threshold values as the sensor readings so the
// task carries meaningful data when it is later displayed or processed.
// Time complexity: O(n) — enqueuePriority insertion sort
void priorityFireResponse() {
    cout << "\n  --- Priority Fire Response (Q3 direct injection) ---\n";
    cout << "  This creates a maximum-priority emergency task in Q3.\n\n";

    Task fireTask = makeTask();
    fireTask.type     = "Critical Fire";
    fireTask.priority = 100;   // maximum possible priority

    cout << "  Origin zone ID (0-" << NUM_ZONES-1 << "): ";
    cin  >> fireTask.data.zoneID;
    if (fireTask.data.zoneID < 0 || fireTask.data.zoneID >= NUM_ZONES) {
        cout << "  Invalid zone. Using zone 0.\n";
        fireTask.data.zoneID = 0;
    }

    // Fill sensor data from threshold values so the task is meaningful
    // (the caller typically uses this when a fire has already been confirmed)
    fireTask.data.temperature = TEMP_FIRE_RISK + 10.0f;  // confirmed above threshold
    fireTask.data.smoke       = SMOKE_FIRE + 10.0f;       // confirmed smoke
    fireTask.data.humidity    = HUMIDITY_DRY - 5.0f;      // confirmed dry
    fireTask.data.windSpeed   = 15.0f;                    // high wind assumed
    fireTask.data.timestamp   = fireTask.taskID;

    enqueuePriority(emergencyQueue, fireTask);   // O(n) insertion sort

    cout << "  Critical fire task #" << fireTask.taskID
         << " injected into Q3 with priority 100.\n";
    cout << "  Zone=" << fireTask.data.zoneID
         << "  Temp=" << fixed << setprecision(1) << fireTask.data.temperature
         << "C  Smoke=" << fireTask.data.smoke << "\n";
    cout << "  Q3 now has " << emergencyQueue.count << " task(s).\n";
}

// ─── Monitoring Getter ────────────────────────────────────────────────────────
int getQueueDepth() {
    return routineQueue.count + surveillanceQueue.count + emergencyQueue.count + decisionQueue.count;
}