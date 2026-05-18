// hash_tables.h
#ifndef HASH_TABLES_H
#define HASH_TABLES_H

#include "globals.h"

// Menu 8 — Hash-Based Fast Access System
void insertHashData();
void retrieveHashData();
void handleCollisions();
void updateCache();
void viewIndexTable();

// Getters for monitoring
int getHashCollisions();

#endif