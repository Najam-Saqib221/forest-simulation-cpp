// IFAMDS - Intelligent Forest Advisory & Multi-Structure Decision System
// Main driver file: contains only the menu loop and top-level navigation.

#include <iostream>
#include <string>

#include "globals.h"
#include "arrays.h"
#include "linked_lists.h"
#include "queues.h"
#include "trees.h"
#include "graphs.h"
#include "hash_tables.h"
#include "monitoring.h"
#include "scenarios.h"

using namespace std;

// ─── Forward declarations for sub-menu functions ──────────────────────────────

void menu_inputEnvironmentalData();
void menu_viewForestGrid();
void menu_eventMemorySystem();
void menu_fireDetectionControl();
void menu_taskScheduling();
void menu_decisionSystem();
void menu_spatialRouting();
void menu_hashAccess();
void menu_systemMonitoring();
void menu_scenarioSimulation();

// ─── Utility ──────────────────────────────────────────────────────────────────

// Clears input buffer after invalid entry
void clearInput() {
    cin.clear();
    cin.ignore(1000, '\n');
}

// Pauses execution until user presses Enter
void pauseMenu() {
    cout << "\n  Press Enter to return to menu...";
    cin.ignore(1000, '\n');
    cin.get();
}

// Prints a consistent section divider
void printDivider() {
    cout << "\n  ===========================================\n";
}

// ─── Main menu ────────────────────────────────────────────────────────────────

void showMainMenu(){
    cout << "\n";
    cout << "  --------------------------------------------\n";
    cout << "  |         IFAMDS  —  Main Menu             |\n";
    cout << "  |   Intelligent Forest Advisory System     |\n";
    cout << "  --------------------------------------------\n";
    cout << "\n";
    cout << "  1.  Input Environmental Data\n";
    cout << "  2.  View Forest Grid Status\n";
    cout << "  3.  Event Memory System\n";
    cout << "  4.  Fire Detection and Control\n";
    cout << "  5.  Task Scheduling System\n";
    cout << "  6.  Decision System\n";
    cout << "  7.  Spatial Routing System\n";
    cout << "  8.  Hash-Based Fast Access System\n";
    cout << "  9.  System Monitoring\n";
    cout << "  10. Scenario Simulation\n";
    cout << "\n";
    cout << "  0.  Exit System\n";
    cout << "\n";
    cout << "  Enter choice: ";
}

// ─── Sub-menus ────────────────────────────────────────────────────────────────

void menu_inputEnvironmentalData() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  1. Input Environmental Data\n";
        printDivider();
        cout << "  1.1  Add Sensor Reading (Temperature, Smoke, Wind)\n";
        cout << "  1.2  Store Data in Dynamic Array\n";
        cout << "  1.3  Compare with Static Baseline\n";
        cout << "  1.4  Validate and Filter Noise\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addSensorReading();          break;
            case 2: storeDynamicArray();          break;
            case 3: compareWithBaseline();        break;
            case 4: validateAndFilterNoise();     break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_viewForestGrid() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  2. View Forest Grid Status\n";
        printDivider();
        cout << "  2.1  Display 1D Time Series Data\n";
        cout << "  2.2  Display 2D Forest Zone Matrix\n";
        cout << "  2.3  View Zone-wise Conditions\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: display1DTimeSeries();        break;
            case 2: display2DForestMatrix();      break;
            case 3: viewZoneConditions();         break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_eventMemorySystem() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  3. Event Memory System\n";
        printDivider();
        cout << "  3.1  Store Event (Linked List)\n";
        cout << "  3.2  Traverse Event History Forward\n";
        cout << "  3.3  Traverse Event History Backward\n";
        cout << "  3.4  Circular Event Monitoring\n";
        cout << "  3.5  Restore Last Stable State\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: storeEvent();                 break;
            case 2: traverseForward();            break;
            case 3: traverseBackward();           break;
            case 4: circularMonitoring();         break;
            case 5: restoreLastStableState();     break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_fireDetectionControl() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  4. Fire Detection and Control\n";
        printDivider();
        cout << "  4.1  Detect Fire Risk (Threshold Check)\n";
        cout << "  4.2  Trigger Emergency Alert\n";
        cout << "  4.3  Priority-Based Fire Response\n";
        cout << "  4.4  Simulate Fire Spread (Graph BFS)\n";
        cout << "  4.5  Allocate Firefighting Resources\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: detectFireRisk();             break;
            case 2: triggerEmergencyAlert();      break;
            case 3: priorityFireResponse();       break;
            case 4: simulateFireSpreadBFS();      break;
            case 5: allocateFirefightingResources(); break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_taskScheduling() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  5. Task Scheduling System\n";
        printDivider();
        cout << "  5.1  Add Routine Task (Queue)\n";
        cout << "  5.2  Add Surveillance Task\n";
        cout << "  5.3  Add Emergency Task (Priority Queue)\n";
        cout << "  5.4  Process Tasks (FIFO / Priority)\n";
        cout << "  5.5  Pause and Resume Tasks\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addRoutineTask();             break;
            case 2: addSurveillanceTask();        break;
            case 3: addEmergencyTask();           break;
            case 4: processTasks();               break;
            case 5: pauseResumeTasks();           break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_decisionSystem() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  6. Decision System\n";
        printDivider();
        cout << "  6.1  Compute Risk Score\n";
        cout << "  6.2  Zone-Level Decision Tree\n";
        cout << "  6.3  Regional Decision Processing\n";
        cout << "  6.4  Global Emergency Decision\n";
        cout << "  6.5  Execute Final Action\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: computeRiskScore();           break;
            case 2: zoneLevelDecision();          break;
            case 3: regionalDecision();           break;
            case 4: globalEmergencyDecision();    break;
            case 5: executeFinalAction();         break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_spatialRouting() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  7. Spatial Routing System\n";
        printDivider();
        cout << "  7.1  Load Graph (Adjacency List)\n";
        cout << "  7.2  Load Graph (Adjacency Matrix)\n";
        cout << "  7.3  BFS Traversal (Fire Spread)\n";
        cout << "  7.4  DFS Traversal (Deep Analysis)\n";
        cout << "  7.5  Compute Safe Path\n";
        cout << "  7.6  Update Blocked Routes\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: loadAdjacencyList();          break;
            case 2: loadAdjacencyMatrix();        break;
            case 3: bfsTraversal();               break;
            case 4: dfsTraversal();               break;
            case 5: computeSafePath();            break;
            case 6: updateBlockedRoutes();        break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_hashAccess() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  8. Hash-Based Fast Access System\n";
        printDivider();
        cout << "  8.1  Insert Data (Hash Table)\n";
        cout << "  8.2  Retrieve Data (O(1) Access)\n";
        cout << "  8.3  Handle Collisions\n";
        cout << "  8.4  Update Cache\n";
        cout << "  8.5  View Index Table\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: insertHashData();             break;
            case 2: retrieveHashData();           break;
            case 3: handleCollisions();           break;
            case 4: updateCache();                break;
            case 5: viewIndexTable();             break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_systemMonitoring() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  9. System Monitoring\n";
        printDivider();
        cout << "  9.1  Monitor System Load\n";
        cout << "  9.2  Track Execution Time\n";
        cout << "  9.3  Detect Bottlenecks\n";
        cout << "  9.4  Optimize Performance\n";
        cout << "  9.5  View System Health\n";
        cout << "\n  0.   Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: monitorSystemLoad();          break;
            case 2: trackExecutionTime();         break;
            case 3: detectBottlenecks();          break;
            case 4: optimizePerformance();        break;
            case 5: viewSystemHealth();           break;
            case 0: break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

void menu_scenarioSimulation() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n";
        printDivider();
        cout << "  10. Scenario Simulation\n";
        printDivider();
        cout << "  10.1  Cascading Fire Scenario\n";
        cout << "  10.2  Sensor Failure Scenario\n";
        cout << "  10.3  Multi-Factor Anomaly Scenario\n";
        cout << "  10.4  System Overload Scenario\n";
        cout << "  10.5  Global Emergency Scenario\n";
        cout << "  10.6  Run Full System Simulation\n";
        cout << "\n  0.    Back to Main Menu\n";
        cout << "\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:  scenario_cascadingFire();        break;
            case 2:  scenario_sensorFailure();        break;
            case 3:  scenario_multiFactorAnomaly();   break;
            case 4:  scenario_systemOverload();       break;
            case 5:  scenario_globalEmergency();      break;
            case 6:  scenario_runFullSimulation();    break;
            case 0:  break;
            default: cout << "  Invalid option.\n"; clearInput();
        }
        if (choice != 0) pauseMenu();
    }
}

// ─── Entry point ──────────────────────────────────────────────────────────────

int main() {
    cout << "\n  Initializing IFAMDS...\n";

    //initializing queue structures
    initializeTaskSystem();
    initArrayLayer();
    int choice = -1;

    while (choice != 0) {
        showMainMenu();
        cin >> choice;

        switch (choice) {
            case 1:  menu_inputEnvironmentalData();  break;
            case 2:  menu_viewForestGrid();          break;
            case 3:  menu_eventMemorySystem();       break;
            case 4:  menu_fireDetectionControl();    break;
            case 5:  menu_taskScheduling();          break;
            case 6:  menu_decisionSystem();          break;
            case 7:  menu_spatialRouting();          break;
            case 8:  menu_hashAccess();              break;
            case 9:  menu_systemMonitoring();        break;
            case 10: menu_scenarioSimulation();      break;
            case 0:
                cout << "\n  Shutting down IFAMDS. Goodbye.\n\n";
                break;
            default:
                cout << "  Invalid option. Try again.\n";
                clearInput();
        }
    }

    return 0;
}