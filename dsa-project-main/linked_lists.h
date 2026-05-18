// linked_lists.h
#ifndef LINKED_LISTS_H
#define LINKED_LISTS_H

#include "globals.h"

// Node for Singly and Circular Linked Lists (L1-L3, L7-L10)
struct SingleNode {
    Event data;
    SingleNode* next;
};

// Node for Doubly Linked Lists (L4-L6 Correction Chains)
struct DoubleNode {
    Event data;
    DoubleNode* prev;
    DoubleNode* next;
};

// Menu 3 — Event Memory System
void storeEvent();
void traverseForward();
void traverseBackward();
void circularMonitoring();
void restoreLastStableState();

// Getters for monitoring
int getEventCount();

#endif