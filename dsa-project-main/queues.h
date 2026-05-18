// queues.h
// Queue-Based Scheduling Engine — Section 2.3
//
// Four queue instances matching the spec (Section 2.3.2):
//   Q1 routineQueue      — FIFO, routine sensor monitoring tasks      (priority 1)
//   Q2 surveillanceQueue — FIFO, continuous high-frequency zone tasks  (priority 2)
//   Q3 emergencyQueue    — Priority queue, danger/fire events          (priority 3-100)
//   Q4 decisionQueue     — FIFO, multi-factor combined decision tasks  (priority 2)
//
// Time complexities:
//   FIFO enqueue/dequeue : O(1)   — circular buffer index arithmetic
//   Priority enqueue     : O(n)   — insertion sort to maintain sorted order
//   Priority dequeue     : O(1)   — highest-priority task always at index 0
//   Display              : O(n)   — single linear scan

#ifndef QUEUES_H
#define QUEUES_H

#include "globals.h"

// ─── Queue Structures ─────────────────────────────────────────────────────────

// FIFO circular buffer queue — used for Q1, Q2, Q4
// front: index of oldest task (next to be dequeued)
// rear : index of most-recently enqueued task
// count: number of tasks currently held
struct TaskQueue {
    Task tasks[QUEUE_CAPACITY];
    int  front;
    int  rear;
    int  count;
};

// Sorted array priority queue — used for Q3 (emergency)
// tasks[0] always holds the task with the highest priority value.
// On enqueue, insertion sort places the new task at the correct position.
// On dequeue, tasks[0] is removed and the array shifts left by one.
struct PriorityTaskQueue {
    Task tasks[QUEUE_CAPACITY];
    int  count;
};

// ─── System initialisation ────────────────────────────────────────────────────

void initializeTaskSystem();   // initialises all four queue instances

// ─── Low-level FIFO operations — O(1) each ───────────────────────────────────

void initializeQueue    (TaskQueue &q);
bool isQueueFull        (TaskQueue &q);
bool isQueueEmpty       (TaskQueue &q);
void enqueue            (TaskQueue &q, Task t);
Task dequeue            (TaskQueue &q);
void displayQueue       (const char* label, TaskQueue &q);

// ─── Low-level priority queue operations ─────────────────────────────────────

void initializePriorityQueue  (PriorityTaskQueue &pq);
bool isPriorityQueueFull      (PriorityTaskQueue &pq);
bool isPriorityQueueEmpty     (PriorityTaskQueue &pq);
void enqueuePriority          (PriorityTaskQueue &pq, Task t); // O(n) insertion sort
Task dequeuePriority          (PriorityTaskQueue &pq);         // O(1) take index 0
void displayPriorityQueue     (const char* label, PriorityTaskQueue &pq);

// ─── Menu 5 functions ────────────────────────────────────────────────────────

void addRoutineTask();       // 5.1 — collect sensor data, enqueue to Q1
void addSurveillanceTask();  // 5.2 — collect sensor data, enqueue to Q2
void addEmergencyTask();     // 5.3 — collect fire data + priority, enqueue to Q3
void addDecisionTask();      // 5.4 — collect multi-factor data, enqueue to Q4
void processTasks();         // 5.5 — dequeue one task respecting Q3 > Q2 > Q4 > Q1
void pauseResumeTasks();     // 5.6 — toggle system pause flag
void viewAllQueues();        // 5.7 — display current state of all four queues

// ─── Menu 4 helper ───────────────────────────────────────────────────────────

void priorityFireResponse(); // injects a critical-priority fire task into Q3

// Getters for monitoring
int getQueueDepth();

#endif