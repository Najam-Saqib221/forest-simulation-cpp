// hash_tables.cpp
// Hash-Based Fast Access System — Section 2.6
//
// Implements O(1) access to dynamic zone states (H1).
// Resolves structural overlaps/collisions using Separate Chaining.

#include <iostream>
#include <iomanip>
#include <string>
#include "hash_tables.h"

using namespace std;

// ─── Module-level state ───────────────────────────────────────────────────────

// Uses TABLE_SIZE = 11 defined in globals.h (Prime number to minimize clustering)

struct HashNode {
    int zoneID;
    float temperature;
    string status;
    HashNode* next;
};

// H1: Active Zone Hash Table
static HashNode* zoneTable[TABLE_SIZE] = {nullptr};

// Simple Modulo Hash Function: O(1) mapping
static int hashFunction(int id) {
    return id % TABLE_SIZE;
}

// ─── Menu 8.1 — Insert Hash Data ──────────────────────────────────────────────
void insertHashData() {
    cout << "\n  --- Insert Zone Data (H1 Active Zone Table) ---\n";
    int id;
    float temp;
    string status;
    
    cout << "  Enter Zone ID to index: "; cin >> id;
    cout << "  Enter Current Temperature (C): "; cin >> temp;
    cout << "  Enter Status (e.g. SAFE, FIRE, MONITOR): "; cin >> status;
    
    int index = hashFunction(id);
    bool collision = (zoneTable[index] != nullptr);
    
    // Separate Chaining for collision resolution (Insert at Head)
    HashNode* newNode = new HashNode{id, temp, status, zoneTable[index]};
    zoneTable[index] = newNode;
    
    cout << "\n  [System] Data hashed to Index " << index << ".\n";
    if (collision) {
        cout << "  [!] Collision detected at Index " << index << ". Resolved using Separate Chaining.\n";
    } else {
        cout << "  [+] Clean insertion (O(1) complexity).\n";
    }
}

// ─── Menu 8.2 — Retrieve Hash Data ────────────────────────────────────────────
void retrieveHashData() {
    cout << "\n  --- Retrieve Zone Data (O(1) Lookup) ---\n";
    int id;
    cout << "  Enter Zone ID to retrieve: "; cin >> id;
    
    int index = hashFunction(id);
    HashNode* curr = zoneTable[index];
    int steps = 0;
    
    while (curr) {
        steps++;
        if (curr->zoneID == id) {
            cout << "\n  [HIT] Data found at Index " << index << " in " << steps << " step(s)!\n";
            cout << "  -> Zone ID: " << curr->zoneID << "\n";
            cout << "  -> Temp:    " << curr->temperature << " C\n";
            cout << "  -> Status:  " << curr->status << "\n";
            return;
        }
        curr = curr->next;
    }
    cout << "\n  [MISS] Zone ID " << id << " not found in the hash table.\n";
}

// ─── Menu 8.3 — Handle Collisions ─────────────────────────────────────────────
void handleCollisions() {
    cout << "\n  --- Collision Handling Analysis (Chaining) ---\n";
    int collisionCount = 0;
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* curr = zoneTable[i];
        int chainLength = 0;
        while (curr) {
            chainLength++;
            curr = curr->next;
        }
        if (chainLength > 1) {
            collisionCount++;
            cout << "  Index " << i << " has a collision chain of length " << chainLength << ":\n    ";
            curr = zoneTable[i];
            while (curr) {
                cout << "[Z" << curr->zoneID << "] -> ";
                curr = curr->next;
            }
            cout << "NULL\n";
        }
    }
    
    if (collisionCount == 0) {
        cout << "  No collisions currently exist in the system.\n";
        cout << "  (Insert multiple zones that share the same modulo " << TABLE_SIZE << " to test collisions).\n";
    } else {
        cout << "\n  Total indices with collisions: " << collisionCount << ".\n";
        cout << "  System is gracefully maintaining data integrity via O(K) chain traversal.\n";
    }
}

// ─── Menu 8.4 — Update Cache ──────────────────────────────────────────────────
void updateCache() {
    cout << "\n  --- Update Zone Cache State ---\n";
    int id;
    cout << "  Enter Zone ID to update: "; cin >> id;
    
    int index = hashFunction(id);
    HashNode* curr = zoneTable[index];
    
    while (curr) {
        if (curr->zoneID == id) {
            cout << "  Zone found! Current Status is [" << curr->status << "] at " << curr->temperature << "C.\n";
            cout << "  Enter New Temperature (C): "; cin >> curr->temperature;
            cout << "  Enter New Status: "; cin >> curr->status;
            cout << "  [+] Zone Cache updated successfully in O(1) time.\n";
            return;
        }
        curr = curr->next;
    }
    cout << "  [!] Zone ID " << id << " is not tracked in the cache. Insert it first.\n";
}

// ─── Menu 8.5 — View Index Table ──────────────────────────────────────────────
void viewIndexTable() {
    cout << "\n  --- Complete Hash Index Table (Size " << TABLE_SIZE << ") ---\n";
    cout << "  " << string(60, '-') << "\n";
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << "  Index " << i << " | ";
        HashNode* curr = zoneTable[i];
        if (!curr) {
            cout << "(Empty)";
        }
        while (curr) {
            cout << "[ID:" << curr->zoneID << " | " << curr->status << " | " << curr->temperature << "C] -> ";
            curr = curr->next;
        }
        if (zoneTable[i]) cout << "NULL";
        cout << "\n";
    }
    cout << "  " << string(60, '-') << "\n";
}

// ─── Monitoring Getter ────────────────────────────────────────────────────────
int getHashCollisions() {
    int collisionCount = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* curr = zoneTable[i];
        int chainLength = 0;
        while (curr) {
            chainLength++;
            curr = curr->next;
        }
        if (chainLength > 1) {
            collisionCount++;
        }
    }
    return collisionCount;
}