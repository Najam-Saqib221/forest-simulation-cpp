// linked_lists.cpp
// Linked Data Event Memory Layer — Section 2.2
//
// Implements required linked list structures:
//   L1: Raw Event Stream (Singly Linked)     — O(1) Append
//   L2: Verified Event Stream (Singly Linked)— O(1) Append
//   L3: Anomaly Event Stream (Singly Linked) — O(1) Append
//   L4/L5: Event History (Doubly Linked)     — O(N) Traversal, O(N) Rollback
//   L7: Circular Monitoring Loop             — O(N) Continuous Scan


#include <iostream>
#include <iomanip>
#include <cmath>
#include "linked_lists.h"

using namespace std;

// ─── Module-level state (Linked List Heads/Tails) ─────────────────────────────

// L1: Raw Event Stream
static SingleNode* rawHead = nullptr;
static SingleNode* rawTail = nullptr;

// L2: Verified Event Stream
static SingleNode* verifiedHead = nullptr;
static SingleNode* verifiedTail = nullptr;

// L3: Anomaly Event Stream
static SingleNode* anomalyHead = nullptr;
static SingleNode* anomalyTail = nullptr;

// L4/L5: Forward/Backward Correction Chain (Event History)
static DoubleNode* historyHead = nullptr;
static DoubleNode* historyTail = nullptr;

// L7: Local Monitoring Loop (Circular)
static SingleNode* circularHead = nullptr;
static SingleNode* circularTail = nullptr;

static int eventCounter = 0;

// ─── Helper functions to append nodes ─────────────────────────────────────────

static void appendSingle(SingleNode*& head, SingleNode*& tail, Event e) {
    SingleNode* newNode = new SingleNode{e, nullptr};
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

static void appendDouble(DoubleNode*& head, DoubleNode*& tail, Event e) {
    DoubleNode* newNode = new DoubleNode{e, nullptr, nullptr};
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

static void appendCircular(SingleNode*& head, SingleNode*& tail, Event e) {
    SingleNode* newNode = new SingleNode{e, nullptr};
    if (!head) {
        head = tail = newNode;
        newNode->next = head; // circular link
    } else {
        tail->next = newNode;
        tail = newNode;
        tail->next = head; // maintain circular link
    }
}

// ─── Menu 3.1 — Store Event ───────────────────────────────────────────────────
// Time complexity: O(1) for appending to tail of all lists
void storeEvent() {
    if (eventCounter >= MAX_EVENTS) {
        cout << "\n  [LinkedLists] Memory capacity reached (" << MAX_EVENTS << " events).\n";
        return;
    }

    Event e;
    cout << "\n  --- Store Event (Event Memory Layer) ---\n";
    cout << "  Zone ID (0-" << NUM_ZONES-1 << "): ";
    cin >> e.zoneID;
    if (e.zoneID < 0 || e.zoneID >= NUM_ZONES) { cout << "  Invalid zone.\n"; return; }
    
    cout << "  Temperature Value (C): ";
    cin >> e.value;
    e.timestamp = ++eventCounter;

    // 1. Unconditionally store in Raw Stream (L1)
    appendSingle(rawHead, rawTail, e);
    cout << "  [+] Stored in Raw Event Stream (L1).\n";

    // 2. Validate and filter (Section 2.2.2)
    bool isInvalid = (e.value < TEMP_MIN_LIMIT || e.value > TEMP_MAX_LIMIT);
    bool isNoise = false;
    bool isAnomaly = false;

    if (!isInvalid) {
        // Check for noise against previous valid event
        if (historyTail) {
            float diff = fabs(e.value - historyTail->data.value);
            if (diff >= DELTA) isNoise = true;
        }
        
        // Check for anomaly
        if (fabs(e.value - TEMP_NORMAL) > THETA) {
            isAnomaly = true;
        }
    }

    if (isInvalid) {
        cout << "  [-] Rejected: Invalid physical limits.\n";
    } else if (isNoise) {
        cout << "  [-] Rejected: Noise detected (change >= DELTA).\n";
        // As per PDF: Data_verified = Data_raw - Noise
    } else if (isAnomaly) {
        appendSingle(anomalyHead, anomalyTail, e);
        cout << "  [!] Anomaly detected. Stored in Anomaly Stream (L3).\n";
        
        // Store in main history & monitoring loops
        appendDouble(historyHead, historyTail, e);
        appendCircular(circularHead, circularTail, e);
        cout << "  [+] Added to History Chain (L4/L5) and Circular Loop (L7).\n";
    } else {
        appendSingle(verifiedHead, verifiedTail, e);
        cout << "  [+] Passed verification. Stored in Verified Stream (L2).\n";
        
        // Store in main history & monitoring loops
        appendDouble(historyHead, historyTail, e);
        appendCircular(circularHead, circularTail, e);
        cout << "  [+] Added to History Chain (L4/L5) and Circular Loop (L7).\n";
    }
}

// ─── Menu 3.2 — Traverse Forward ──────────────────────────────────────────────
// Traverses the doubly linked list (L4) from head to tail.
// Time complexity: O(n)
void traverseForward() {
    cout << "\n  --- Traverse Event History Forward (L4 Chain) ---\n";
    if (!historyHead) {
        cout << "  Event history is empty.\n";
        return;
    }
    
    cout << "  " << setw(6) << "Time" << setw(8) << "Zone" << setw(12) << "Temp(C)\n";
    cout << "  " << string(30, '-') << "\n";
    
    DoubleNode* curr = historyHead;
    while (curr) {
        cout << "  " << setw(6) << curr->data.timestamp 
             << setw(8) << curr->data.zoneID 
             << setw(12) << fixed << setprecision(1) << curr->data.value << "\n";
        curr = curr->next;
    }
}

// ─── Menu 3.3 — Traverse Backward ─────────────────────────────────────────────
// Traverses the doubly linked list (L5) from tail to head.
// Time complexity: O(n)
void traverseBackward() {
    cout << "\n  --- Traverse Event History Backward (L5 Chain) ---\n";
    if (!historyTail) {
        cout << "  Event history is empty.\n";
        return;
    }
    
    cout << "  " << setw(6) << "Time" << setw(8) << "Zone" << setw(12) << "Temp(C)\n";
    cout << "  " << string(30, '-') << "\n";
    
    DoubleNode* curr = historyTail;
    while (curr) {
        cout << "  " << setw(6) << curr->data.timestamp 
             << setw(8) << curr->data.zoneID 
             << setw(12) << fixed << setprecision(1) << curr->data.value << "\n";
        curr = curr->prev;
    }
}

// ─── Menu 3.4 — Circular Event Monitoring ─────────────────────────────────────
// Traverses the circular linked list (L7) for a fixed number of laps.
// Time complexity: O(n) per lap
void circularMonitoring() {
    cout << "\n  --- Circular Event Monitoring (L7 Loop) ---\n";
    if (!circularHead) {
        cout << "  Monitoring loop is empty.\n";
        return;
    }
    
    // Count nodes to determine lap size
    int nodesInLoop = 0;
    SingleNode* temp = circularHead;
    do {
        nodesInLoop++;
        temp = temp->next;
    } while (temp != circularHead);

    int totalSteps = nodesInLoop * 2; // Simulate 2 full monitoring cycles
    cout << "  Loop contains " << nodesInLoop << " active events. Running 2 continuous cycles:\n\n";

    SingleNode* curr = circularHead;
    for (int i = 0; i < totalSteps; i++) {
        cout << "  [Scan " << setw(2) << i+1 << "] Time: " << setw(3) << curr->data.timestamp 
             << " | Zone: " << setw(2) << curr->data.zoneID 
             << " | Temp: " << fixed << setprecision(1) << curr->data.value << "C\n";
        curr = curr->next;
    }
    cout << "\n  ... (continuous background monitoring continues) ...\n";
}

// ─── Menu 3.5 — Restore Last Stable State ─────────────────────────────────────
// Backtracks through the doubly linked history (L5) to find the most recent
// stable event (value close to TEMP_NORMAL). Reconstructs chain from that point.
// Time complexity: O(n) to scan backward
void restoreLastStableState() {
    cout << "\n  --- Restore Last Stable State (Correction & Rollback) ---\n";
    if (!historyTail) {
        cout << "  No event history to restore from.\n";
        return;
    }

    DoubleNode* curr = historyTail;
    bool foundStable = false;
    int rollbackCount = 0;

    // Track backward to find stable state (|value - NORMAL| <= THETA)
    while (curr) {
        if (fabs(curr->data.value - TEMP_NORMAL) <= THETA) {
            foundStable = true;
            break;
        }
        rollbackCount++;
        curr = curr->prev;
    }

    if (foundStable) {
        cout << "  Found stable state at Time " << curr->data.timestamp 
             << " (Temp: " << curr->data.value << "C in Zone " << curr->data.zoneID << ").\n";
             
        if (rollbackCount > 0) {
            cout << "  Rolling back " << rollbackCount << " unstable/anomaly event(s)...\n";
            
            // Execute rollback by truncating the list at 'curr'
            DoubleNode* toDelete = curr->next;
            curr->next = nullptr;
            historyTail = curr;

            // Free memory for truncated nodes
            while (toDelete) {
                DoubleNode* nextNode = toDelete->next;
                delete toDelete;
                toDelete = nextNode;
            }

            cout << "  [L6 Sync] System history restored and synchronized to Time " 
                 << curr->data.timestamp << ".\n";
        } else {
            cout << "  System is currently stable. No rollback required.\n";
        }
    } else {
        cout << "  No completely stable state found in accessible history.\n";
        cout << "  System may require manual reset or emergency overrides.\n";
    }
}

// ─── Monitoring Getter ────────────────────────────────────────────────────────
int getEventCount() {
    return eventCounter;
}