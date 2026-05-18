// graphs.h
#ifndef GRAPHS_H
#define GRAPHS_H

#include "globals.h"

// Menu 7 — Spatial Routing System
void loadAdjacencyList();
void loadAdjacencyMatrix();
void bfsTraversal();
void dfsTraversal();
void computeSafePath();
void updateBlockedRoutes();

// Menu 4 — called from fire detection
void simulateFireSpreadBFS();

#endif