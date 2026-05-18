// graphs.cpp
// Graph-Based Routing Layer — Section 2.5
//
// Implements Spatial Routing using graphs to map forest zones and paths.
// G1: Adjacency List Graph   — Space: O(V + E)
// G2: Adjacency Matrix Graph — Space: O(V^2)
// Time Complexities:
//   BFS (Fire Spread):           O(V + E)
//   DFS (Deep Analysis):         O(V + E)
//   Dijkstra's (Safe Path Cost): O(V^2) using array-based priority queue


#include <iostream>
#include <iomanip>
#include "graphs.h"

using namespace std;

// ─── Module-level state ───────────────────────────────────────────────────────

struct AdjNode {
    int zoneID;
    float distance;
    float danger;
    AdjNode* next;
};

static AdjNode* adjList[NUM_ZONES];
static float adjMatrix[NUM_ZONES][NUM_ZONES];
static float dangerMatrix[NUM_ZONES][NUM_ZONES];
static bool graphLoaded = false;

// ─── Helper function to initialize graph ──────────────────────────────────────
static void addEdge(int u, int v, float dist) {
    adjMatrix[u][v] = dist;
    adjMatrix[v][u] = dist;
    adjList[u] = new AdjNode{v, dist, 0.0f, adjList[u]};
    adjList[v] = new AdjNode{u, dist, 0.0f, adjList[v]};
}

static void initGraphIfEmpty() {
    if (graphLoaded) return;
    
    for (int i = 0; i < NUM_ZONES; i++) {
        adjList[i] = nullptr;
        for (int j = 0; j < NUM_ZONES; j++) {
            adjMatrix[i][j] = -1.0f;
            dangerMatrix[i][j] = 0.0f;
        }
    }
    
    // Create a realistic connected forest topology for 10 zones
    addEdge(0, 1, 5.0f);
    addEdge(0, 2, 8.0f);
    addEdge(1, 3, 6.0f);
    addEdge(1, 4, 9.0f);
    addEdge(2, 4, 7.0f);
    addEdge(3, 5, 4.0f);
    addEdge(4, 5, 5.0f);
    addEdge(4, 6, 8.0f);
    addEdge(5, 7, 3.0f);
    addEdge(6, 7, 6.0f);
    addEdge(6, 8, 4.0f);
    addEdge(7, 9, 7.0f);
    addEdge(8, 9, 5.0f);
    
    graphLoaded = true;
}

// ─── Menu 7.1 — Load Adjacency List ───────────────────────────────────────────
void loadAdjacencyList() {
    initGraphIfEmpty();
    cout << "\n  --- G1: Adjacency List Graph ---\n";
    cout << "  (Stores direct connections for each zone)\n\n";
    
    for (int i = 0; i < NUM_ZONES; i++) {
        cout << "  Zone " << setw(2) << i << " -> ";
        AdjNode* curr = adjList[i];
        if (!curr) cout << "No connections";
        while (curr) {
            cout << "[Z" << curr->zoneID << "|d:" << curr->distance << "] ";
            curr = curr->next;
        }
        cout << "\n";
    }
}

// ─── Menu 7.2 — Load Adjacency Matrix ─────────────────────────────────────────
void loadAdjacencyMatrix() {
    initGraphIfEmpty();
    cout << "\n  --- G2: Adjacency Matrix Graph ---\n";
    cout << "  (Stores all connections in a spatial grid format)\n\n";
    
    cout << "       ";
    for (int i = 0; i < NUM_ZONES; i++) cout << "Z" << setw(3) << left << i << " ";
    cout << "\n  " << string(55, '-') << "\n";
    
    for (int i = 0; i < NUM_ZONES; i++) {
        cout << "  Z" << setw(2) << left << i << " | ";
        for (int j = 0; j < NUM_ZONES; j++) {
            if (adjMatrix[i][j] == -1.0f) cout << " --  ";
            else if (adjMatrix[i][j] == PATH_BLOCKED) cout << " BLK ";
            else cout << setw(3) << left << adjMatrix[i][j] << "  ";
        }
        cout << "\n";
    }
}

// ─── Menu 7.3 — BFS Traversal ─────────────────────────────────────────────────
void bfsTraversal() {
    initGraphIfEmpty();
    cout << "\n  --- BFS Traversal (Simulating Fire Spread) ---\n";
    int startZone;
    cout << "  Enter Start Zone for Fire (0-" << NUM_ZONES-1 << "): "; cin >> startZone;
    if (startZone < 0 || startZone >= NUM_ZONES) { cout << "  Invalid zone.\n"; return; }
    
    bool visited[NUM_ZONES] = {false};
    int q[NUM_ZONES];
    int front = 0, rear = 0;
    
    q[rear++] = startZone;
    visited[startZone] = true;
    
    cout << "\n  [Fire Spread Propagation Level-by-Level]:\n  ";
    while (front < rear) {
        int curr = q[front++];
        cout << "Zone " << curr << " -> ";
        for (int i = 0; i < NUM_ZONES; i++) {
            if (adjMatrix[curr][i] > 0 && adjMatrix[curr][i] != PATH_BLOCKED && !visited[i]) {
                visited[i] = true;
                q[rear++] = i;
            }
        }
    }
    cout << "END\n";
}

// ─── Menu 7.4 — DFS Traversal ─────────────────────────────────────────────────
void dfsHelper(int curr, bool visited[]) {
    visited[curr] = true;
    cout << "Zone " << curr << " -> ";
    for (int i = 0; i < NUM_ZONES; i++) {
        if (adjMatrix[curr][i] > 0 && adjMatrix[curr][i] != PATH_BLOCKED && !visited[i]) {
            dfsHelper(i, visited);
        }
    }
}

void dfsTraversal() {
    initGraphIfEmpty();
    cout << "\n  --- DFS Traversal (Deep Analysis of Paths) ---\n";
    int startZone;
    cout << "  Enter Start Zone (0-" << NUM_ZONES-1 << "): "; cin >> startZone;
    if (startZone < 0 || startZone >= NUM_ZONES) { cout << "  Invalid zone.\n"; return; }
    
    bool visited[NUM_ZONES] = {false};
    cout << "\n  [Deep Depth-First Search Path]:\n  ";
    dfsHelper(startZone, visited);
    cout << "END\n";
}

// ─── Menu 7.5 — Compute Safe Path ─────────────────────────────────────────────
// Uses Dijkstra's algorithm. Cost = Distance * (1 + Fire/Danger Level)
void computeSafePath() {
    initGraphIfEmpty();
    cout << "\n  --- Compute Safe Path (Dijkstra's Algorithm) ---\n";
    int start, end;
    cout << "  Enter Evacuation Start Zone (0-" << NUM_ZONES-1 << "): "; cin >> start;
    cout << "  Enter Safe Destination Zone (0-" << NUM_ZONES-1 << "): "; cin >> end;
    if (start < 0 || start >= NUM_ZONES || end < 0 || end >= NUM_ZONES) {
        cout << "  Invalid zones.\n"; return;
    }
    
    float dist[NUM_ZONES];
    bool sptSet[NUM_ZONES];
    int parent[NUM_ZONES];
    
    for (int i = 0; i < NUM_ZONES; i++) {
        dist[i] = 99999.0f;
        sptSet[i] = false;
        parent[i] = -1;
    }
    dist[start] = 0.0f;
    
    for (int count = 0; count < NUM_ZONES - 1; count++) {
        float min = 99999.0f;
        int u = -1;
        for (int v = 0; v < NUM_ZONES; v++) {
            if (!sptSet[v] && dist[v] <= min) {
                min = dist[v];
                u = v;
            }
        }
        if (u == -1) break;
        sptSet[u] = true;
        
        for (int v = 0; v < NUM_ZONES; v++) {
            if (!sptSet[v] && adjMatrix[u][v] > 0 && adjMatrix[u][v] != PATH_BLOCKED) {
                // PDF Rule: Updated Cost = Distance * (1 + Fire Level)
                float edgeCost = adjMatrix[u][v] * (1.0f + dangerMatrix[u][v]);
                if (dist[u] + edgeCost < dist[v]) {
                    dist[v] = dist[u] + edgeCost;
                    parent[v] = u;
                }
            }
        }
    }
    
    if (dist[end] >= 99999.0f) {
        cout << "\n  [!] CRITICAL: No safe path exists! All routes are blocked.\n";
    } else {
        cout << "\n  [SAFE ROUTE FOUND]\n";
        cout << "  Total Path Cost: " << fixed << setprecision(2) << dist[end] << "\n  Path: ";
        
        int curr = end;
        int path[NUM_ZONES];
        int idx = 0;
        while (curr != -1) {
            path[idx++] = curr;
            curr = parent[curr];
        }
        for (int i = idx - 1; i >= 0; i--) {
            cout << "Zone " << path[i] << (i == 0 ? "" : " -> ");
        }
        cout << "\n";
    }
}

// ─── Menu 7.6 — Update Blocked Routes ─────────────────────────────────────────
// Allows increasing danger (which increases path cost) or completely blocking a path.
void updateBlockedRoutes() {
    initGraphIfEmpty();
    cout << "\n  --- Update Fire-Aware Path Costs & Blockades ---\n";
    int u, v;
    float danger;
    cout << "  Enter Route Zone U: "; cin >> u;
    cout << "  Enter Route Zone V: "; cin >> v;
    if (u < 0 || u >= NUM_ZONES || v < 0 || v >= NUM_ZONES) {
        cout << "  Invalid zones.\n"; return;
    }
    if (adjMatrix[u][v] <= 0) {
        cout << "  No direct path exists between Zone " << u << " and " << v << ".\n";
        return;
    }
    
    cout << "  Enter Fire Danger Level (0.0 to 1.0) OR -1 to completely BLOCK route: "; 
    cin >> danger;
    
    if (danger == -1) {
        adjMatrix[u][v] = PATH_BLOCKED;
        adjMatrix[v][u] = PATH_BLOCKED;
        cout << "\n  [!] Route between Zone " << u << " and Zone " << v << " is now IMPASSABLE.\n";
    } else {
        dangerMatrix[u][v] = danger;
        dangerMatrix[v][u] = danger;
        cout << "\n  [+] Danger level on route " << u << "-" << v << " updated to " << danger << ".\n";
        cout << "      (This will automatically increase its path cost in safe routing calculations).\n";
    }
}

// ─── Menu 4.4 — Simulate Fire Spread BFS ──────────────────────────────────────
void simulateFireSpreadBFS() {
    // Exact same logic as 7.3, acting as a shortcut from the Fire Detection menu
    bfsTraversal();
}