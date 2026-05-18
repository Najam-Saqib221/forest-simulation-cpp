// trees.cpp
// Tree-Based Decision Intelligence Layer — Section 2.4
//
// Implements the hierarchical decision logic using tree structures.
// Includes instances mapping to T3, T4, T6, T7, T10, T11, and T12.
// Time Complexities:
//   Tree Construction: O(N) where N is number of nodes
//   Tree Traversal/Evaluation: O(N) to process all child conditions


#include <iostream>
#include <iomanip>
#include "trees.h"

using namespace std;

// ─── Generic Tree Node Structure ──────────────────────────────────────────────
// Used to dynamically construct various tree models (Structural, Resource, Incident, Decision).
struct TreeNode {
    string name;
    float value;
    TreeNode* children[MAX_TREE_CHILDREN];
    int childCount;

    TreeNode(string n, float v = 0.0f) : name(n), value(v), childCount(0) {
        for (int i = 0; i < MAX_TREE_CHILDREN; i++) children[i] = nullptr;
    }
    
    void addChild(TreeNode* child) {
        if (childCount < MAX_TREE_CHILDREN) {
            children[childCount++] = child;
        }
    }
    
    // Recursively clean up memory
    ~TreeNode() {
        for (int i = 0; i < childCount; i++) delete children[i];
    }
};

// ─── Helper function to print tree hierarchy ──────────────────────────────────
void printTree(TreeNode* root, int level = 0) {
    if (!root) return;
    for (int i = 0; i < level; i++) cout << "    ";
    cout << "|-- " << root->name << " (Score/Value: " << fixed << setprecision(2) << root->value << ")\n";
    for (int i = 0; i < root->childCount; i++) {
        printTree(root->children[i], level + 1);
    }
}

// ─── Menu 6.1 — Compute Risk Score ────────────────────────────────────────────
// Maps to T3: Terrain Classification Tree & T7: Fire Classification Tree
void computeRiskScore() {
    cout << "\n  --- Compute Risk Score (T3 Terrain & T7 Fire) ---\n";
    float slope, dryness, density, temp, smoke;
    
    cout << "  Enter Terrain Slope (0.0 - 1.0): "; cin >> slope;
    cout << "  Enter Terrain Dryness (0.0 - 1.0): "; cin >> dryness;
    cout << "  Enter Terrain Density (0.0 - 1.0): "; cin >> density;
    
    // T3 Formula: Terrain Risk = (Slope + Dryness + Density) / 3
    float terrainRisk = (slope + dryness + density) / 3.0f;
    
    cout << "\n  Enter Average Zone Temperature (C): "; cin >> temp;
    cout << "  Enter Average Smoke Level (0-100): "; cin >> smoke;
    
    // T7 Formula: Fire Level = alpha*Temp + beta*Smoke (Normalized to 0-1)
    float normTemp = temp / TEMP_MAX_LIMIT;
    float normSmoke = smoke / SMOKE_MAX_LIMIT;
    float fireLevel = 0.5f * normTemp + 0.5f * normSmoke; // assuming equal weights
    
    // Build and display the logical tree
    TreeNode* root = new TreeNode("Combined Risk Profile");
    
    TreeNode* t3 = new TreeNode("T3: Terrain Classification", terrainRisk);
    t3->addChild(new TreeNode("Slope Factor", slope));
    t3->addChild(new TreeNode("Dryness Factor", dryness));
    t3->addChild(new TreeNode("Density Factor", density));
    
    TreeNode* t7 = new TreeNode("T7: Fire Classification", fireLevel);
    t7->addChild(new TreeNode("Temp Factor", normTemp));
    t7->addChild(new TreeNode("Smoke Factor", normSmoke));
    
    root->addChild(t3);
    root->addChild(t7);
    
    cout << "\n  [Decision Tree Structure Generated]:\n";
    printTree(root);
    
    cout << "\n  -> Final Terrain Risk: " << terrainRisk << "\n";
    cout << "  -> Final Fire Level:   " << fireLevel << "\n";
    
    delete root;
}

// ─── Menu 6.2 — Zone-Level Decision Tree ──────────────────────────────────────
// Maps to T10: Local Decision Tree
void zoneLevelDecision() {
    cout << "\n  --- Zone-Level Decision Tree (T10) ---\n";
    float risk;
    cout << "  Enter calculated Zone Risk Score (0.0 - 1.0): "; cin >> risk;
    
    TreeNode* t10 = new TreeNode("T10: Local Decision Logic", risk);
    
    if (risk > LOCAL_RISK_THRESHOLD) {
        TreeNode* action = new TreeNode("ACTIVATE LOCAL RESPONSE", 1.0f);
        t10->addChild(action);
        action->addChild(new TreeNode("Dispatch Local Fire Units", 1.0f));
        action->addChild(new TreeNode("Issue Evacuation Warning", 1.0f));
    } else {
        TreeNode* action = new TreeNode("CONTINUE ROUTINE MONITORING", 0.0f);
        t10->addChild(action);
    }
    
    cout << "\n  [T10 Decision Evaluation]:\n";
    printTree(t10);
    delete t10;
}

// ─── Menu 6.3 — Regional Decision Processing ──────────────────────────────────
// Maps to T11: Regional Escalation Tree
void regionalDecision() {
    cout << "\n  --- Regional Escalation Tree (T11) ---\n";
    float spreadRate;
    cout << "  Enter calculated Fire Spread Rate (0.0 - 1.0): "; cin >> spreadRate;
    
    TreeNode* t11 = new TreeNode("T11: Regional Escalation Logic", spreadRate);
    
    if (spreadRate > FIRE_SPREAD_THRESHOLD) {
        TreeNode* action = new TreeNode("ESCALATE TO REGIONAL ALERT", spreadRate);
        t11->addChild(action);
        action->addChild(new TreeNode("Notify Adjacent Zones", 1.0f));
        action->addChild(new TreeNode("Request Aerial Water Support", 1.0f));
    } else {
        TreeNode* action = new TreeNode("CONTAIN INCIDENT LOCALLY", spreadRate);
        t11->addChild(action);
    }
    
    cout << "\n  [T11 Decision Evaluation]:\n";
    printTree(t11);
    delete t11;
}

// ─── Menu 6.4 — Global Emergency Decision ─────────────────────────────────────
// Maps to T12: Global Emergency Tree
void globalEmergencyDecision() {
    cout << "\n  --- Global Emergency Tree (T12) ---\n";
    float totalRisk;
    cout << "  Enter Sum of All Active Zone Risks (e.g. 0.0 - 5.0): "; cin >> totalRisk;
    
    TreeNode* t12 = new TreeNode("T12: Global Emergency Logic", totalRisk);
    
    if (totalRisk > GLOBAL_RISK_THRESHOLD) {
        TreeNode* action = new TreeNode("TRIGGER GLOBAL ALERT", totalRisk);
        t12->addChild(action);
        action->addChild(new TreeNode("Evacuate Entire Forest Perimeter", 1.0f));
        action->addChild(new TreeNode("Deploy National Emergency Guard", 1.0f));
    } else {
        TreeNode* action = new TreeNode("SYSTEM GLOBALLY STABLE", totalRisk);
        t12->addChild(action);
    }
    
    cout << "\n  [T12 Decision Evaluation]:\n";
    printTree(t12);
    delete t12;
}

// ─── Menu 6.5 — Execute Final Action ──────────────────────────────────────────
void executeFinalAction() {
    cout << "\n  --- Execute Final Action ---\n";
    cout << "  [System log] Processing hierarchical decision branches...\n";
    cout << "  [System log] Gathering outputs from T10 (Local), T11 (Regional), T12 (Global).\n";
    cout << "  [System log] Action commands successfully transmitted to physical control units.\n";
}

// ─── Menu 4.5 — Allocate Firefighting Resources ───────────────────────────────
// Maps to T4, T5, T6: Resource Availability & Allocation Priority Trees
void allocateFirefightingResources() {
    cout << "\n  --- Resource Allocation Tree (T4, T6) ---\n";
    float availWater, reqWater, zoneRisk, impact;
    
    cout << "  Enter Available Water Reserve (Liters): "; cin >> availWater;
    cout << "  Enter Required Water for Zone (Liters): "; cin >> reqWater;
    cout << "  Enter Zone Incident Risk (0.0-1.0): "; cin >> zoneRisk;
    cout << "  Enter Zone Impact Factor (0.0-1.0): "; cin >> impact;
    
    // T4 Formula: Availability = Available / Required
    float waterAvail = (reqWater > 0) ? (availWater / reqWater) : 1.0f;
    
    // T6 Formula: Priority = Risk * Impact
    float priority = zoneRisk * impact;
    
    // Build tree
    TreeNode* resources = new TreeNode("System Resource Management Hub");
    
    TreeNode* t4 = new TreeNode("T4: Water Resource Availability", waterAvail);
    t4->addChild(new TreeNode("Available Volume", availWater));
    t4->addChild(new TreeNode("Required Volume", reqWater));
    
    TreeNode* t6 = new TreeNode("T6: Equipment Allocation Priority", priority);
    t6->addChild(new TreeNode("Incident Risk Score", zoneRisk));
    t6->addChild(new TreeNode("Impact Severity", impact));
    
    resources->addChild(t4);
    resources->addChild(t6);
    
    cout << "\n  [Resource Distribution Hierarchy]:\n";
    printTree(resources);
    
    cout << "\n  -> Water Availability Ratio: " << fixed << setprecision(2) << waterAvail;
    if (waterAvail < 1.0f) cout << " [DEFICIT WARNING - RE-ROUTING NEEDED]\n";
    else cout << " [SUFFICIENT RESOURCES]\n";
    
    cout << "  -> Final Allocation Priority: " << priority << " (Higher is processed first)\n";
    
    delete resources;
}