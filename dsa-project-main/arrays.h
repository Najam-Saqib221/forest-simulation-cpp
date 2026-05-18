// arrays.h
#ifndef ARRAYS_H
#define ARRAYS_H

#include "globals.h"

// call function before menu loop
void initArrayLayer();

// Menu 1 — Input Environmental Data
void addSensorReading();
void storeDynamicArray();
void compareWithBaseline();
void validateAndFilterNoise();

// Menu 2 — View Forest Grid
void display1DTimeSeries();
void display2DForestMatrix();
void viewZoneConditions();

// Menu 4 — Fire Detection and Control
void detectFireRisk();
void triggerEmergencyAlert();

// Getters for monitoring
int getArrayUsage();

#endif