// arrays.cpp
// Data structures used:
//   A1 — staticBaseline[NUM_ZONES]        : 1D static array  — O(1) access, O(n) scan
//   A2 — sensorStream[SENSOR_STREAM_CAP]  : 1D dynamic array — O(1) append, O(n) scan
//   A3 — forestGrid[GRID_ROWS][GRID_COLS] : 2D static matrix — O(1) cell access
//   A4 — terrainGrid[GRID_ROWS][GRID_COLS]: 2D dynamic matrix — O(1) cell update
//
// Overall time complexities:
//   Ingestion     : O(1) per reading
//   Interpolation : O(1) per missing cell (4-neighbour average)
//   Boundary det. : O(n*m) full scan, O(1) single check
//   Anomaly filter: O(n) over stream

#include <iostream>
#include <cmath>
#include <iomanip>
#include "arrays.h"

using namespace std;

// ─── Module-level state ───────────────────────────────────────────────────────

// A1: Static Environmental Baseline Array
// never modified after initialisation.
// Time complexity: initialisation O(n), lookup O(1)
static SensorReading staticBaseline[NUM_ZONES];

// A2: Dynamic Sensor Stream Array
// Grows as new readings arrive. Index 0 = oldest.
// Time complexity: append O(1), full scan O(n)
static SensorReading sensorStream[SENSOR_STREAM_CAP];
static int           streamCount = 0;

// A3: Static Forest Grid Matrix
// Each cell (r,c) holds the baseline temperature for that spatial position.
// Time complexity: access O(1), full traversal O(n*m)
static float forestGrid[GRID_ROWS][GRID_COLS];

// A4: Dynamic Terrain Expansion Matrix
// Updated live with the most-recent reading for every grid cell.
// Time complexity: update O(1), spatial interpolation O(1) per cell
static float terrainGrid[GRID_ROWS][GRID_COLS];

// ─── One-time initialisation ─────────────────────────────────────────────────

// initArrayLayer()
// Populates A1 baseline and A3/A4 grids with safe default values.
// Time complexity: O(n) for 1-D baseline, O(n*m) for 2-D grids only called once.
void initArrayLayer() {
    for (int i = 0; i < NUM_ZONES; i++) {
        staticBaseline[i].zoneID      = i;
        staticBaseline[i].temperature = TEMP_NORMAL;
        staticBaseline[i].smoke       = SMOKE_NORMAL;
        staticBaseline[i].humidity    = HUMIDITY_NORMAL;
        staticBaseline[i].windSpeed   = 0.0f;
        staticBaseline[i].timestamp   = 0;
    }
    for (int r = 0; r < GRID_ROWS; r++)
        for (int c = 0; c < GRID_COLS; c++) {
            forestGrid[r][c]  = TEMP_NORMAL;
            terrainGrid[r][c] = TEMP_NORMAL;
        }
    cout << "  [Arrays] Layer initialised: baseline, forest grid, terrain grid.\n";
}

// ─── Helper: get the latest reading for a zone ───────────────────────────────
// Time complexity: O(n) — linear scan backward through stream
static const SensorReading* getLatestForZone(int zoneID) {
    for (int i = streamCount - 1; i >= 0; i--)
        if (sensorStream[i].zoneID == zoneID)
            return &sensorStream[i];
    return nullptr;
}

// ─── Menu 1.1 — Add Sensor Reading ───────────────────────────────────────────
// Appends one raw reading to A2 and updates the matching cell in A4.
//
// Time complexity:
//   Append to A2 (sensorStream) : O(1) — direct index write
//   Update A4 (terrainGrid)     : O(1) — zone-to-cell mapping via arithmetic
void addSensorReading() {
    if (streamCount >= SENSOR_STREAM_CAP) {
        cout << "\n  [Arrays] Stream full (cap=" << SENSOR_STREAM_CAP << ").\n";
        return;
    }
    SensorReading r;
    r.timestamp = streamCount + 1;

    cout << "\n  --- Add Sensor Reading ---\n";
    cout << "  Zone ID (0-" << NUM_ZONES-1 << "): ";
    cin  >> r.zoneID;
    if (r.zoneID < 0 || r.zoneID >= NUM_ZONES) { cout << "  Invalid zone.\n"; return; }

    cout << "  Temperature (C): ";   cin >> r.temperature;
    cout << "  Smoke (0-100): ";     cin >> r.smoke;
    cout << "  Humidity (%): ";      cin >> r.humidity;
    cout << "  Wind speed (m/s): ";  cin >> r.windSpeed;

    // O(1) append
    sensorStream[streamCount++] = r;

    // O(1) terrain grid update — zone i maps to row i/GRID_COLS, col i%GRID_COLS
    int row = r.zoneID / GRID_COLS;
    int col = r.zoneID % GRID_COLS;
    if (row < GRID_ROWS) terrainGrid[row][col] = r.temperature;

    cout << "\n  Reading stored. Stream size: " << streamCount << "\n";
    cout << "  Zone " << r.zoneID << " terrain updated to " << r.temperature << " C.\n";
}

// ─── Menu 1.2 — Store Data in Dynamic Array ───────────────────────────────────
// Displays all entries currently in A2 with fill-level indicator.
// Time complexity: O(n) — one pass over the stream
void storeDynamicArray() {
    cout << "\n  --- Dynamic Sensor Stream (A2) ---\n";
    cout << "  Capacity: " << SENSOR_STREAM_CAP << "  |  Stored: " << streamCount << "\n";
    if (streamCount == 0) { cout << "  Stream empty.\n"; return; }

    cout << "\n  " << setw(5)<<"Idx" << setw(7)<<"Zone"
         << setw(10)<<"Temp(C)" << setw(10)<<"Smoke"
         << setw(12)<<"Humidity" << setw(12)<<"Wind" << setw(8)<<"Time" << "\n";
    cout << "  " << string(64,'-') << "\n";

    // O(n) traversal
    for (int i = 0; i < streamCount; i++) {
        const SensorReading& s = sensorStream[i];
        cout << "  " << setw(5)<<i << setw(7)<<s.zoneID
             << setw(10)<<fixed<<setprecision(1)<<s.temperature
             << setw(10)<<s.smoke << setw(12)<<s.humidity
             << setw(12)<<s.windSpeed << setw(8)<<s.timestamp << "\n";
    }
}

// ─── Menu 1.3 — Compare with Static Baseline ─────────────────────────────────
// For each zone with data in A2, computes absolute deviation from A1 baseline.
// Flags zones with deviation > 10 C / 20 smoke / 20% humidity.
//
// Time complexity: O(n * z) where z = NUM_ZONES — one O(n) stream scan per zone.
// In practice z is small (10), so effectively O(n).
void compareWithBaseline() {
    cout << "\n  --- Baseline Comparison (A1 vs A2) ---\n";
    cout << "  Baseline: Temp=" << TEMP_NORMAL << "C  Smoke=" << SMOKE_NORMAL
         << "  Humidity=" << HUMIDITY_NORMAL << "%\n\n";
    if (streamCount == 0) { cout << "  Stream empty.\n"; return; }

    cout << "  " << setw(6)<<"Zone" << setw(12)<<"Temp" << setw(10)<<"dTemp"
         << setw(10)<<"Smoke" << setw(10)<<"dSmoke"
         << setw(12)<<"Humidity" << setw(10)<<"dHum" << "\n";
    cout << "  " << string(70,'-') << "\n";

    for (int z = 0; z < NUM_ZONES; z++) {
        const SensorReading* latest = getLatestForZone(z); // O(n)
        if (!latest) continue;

        float dT = fabs(latest->temperature - staticBaseline[z].temperature);
        float dS = fabs(latest->smoke       - staticBaseline[z].smoke);
        float dH = fabs(latest->humidity    - staticBaseline[z].humidity);

        string flag = (dT>10.0f||dS>20.0f||dH>20.0f) ? " <<< DEVIATION" : "";
        cout << "  " << setw(6)<<z
             << setw(12)<<fixed<<setprecision(1)<<latest->temperature
             << setw(10)<<dT << setw(10)<<latest->smoke << setw(10)<<dS
             << setw(12)<<latest->humidity << setw(10)<<dH << flag << "\n";
    }
}

// ─── Menu 1.4 — Validate and Filter Noise ────────────────────────────────────
// Scans A2 and applies three checks per reading (Section 2.1.3 + 2.2.2):
//   1. Physical-limit check  — value outside sensor hardware range → INVALID
//   2. Noise/spike check     — |val_i - val_{i-1}| >= DELTA        → NOISE
//   3. Anomaly check         — |val_i - NORMAL| > THETA             → ANOMALY
//
// Time complexity:
//   Physical check : O(1) per reading
//   Noise check    : O(n) per reading (scan backward for previous zone reading)
//   Anomaly check  : O(1) per reading
//   Total          : O(n^2) worst case, O(n) average (sequential zone data)
void validateAndFilterNoise() {
    cout << "\n  --- Validate & Filter Noise ---\n";
    cout << "  DELTA=" << DELTA << "  THETA=" << THETA << "\n\n";
    if (streamCount == 0) { cout << "  Stream empty.\n"; return; }

    int okCnt=0, noiseCnt=0, invalidCnt=0, anomalyCnt=0;

    for (int i = 0; i < streamCount; i++) {
        const SensorReading& cur = sensorStream[i];
        string status = "OK";

        // ── 1. Physical-limit check — O(1) ──────────────────────────────────
        if (cur.temperature < TEMP_MIN_LIMIT || cur.temperature > TEMP_MAX_LIMIT ||
            cur.smoke < 0 || cur.smoke > SMOKE_MAX_LIMIT ||
            cur.humidity < HUMIDITY_MIN || cur.humidity > HUMIDITY_MAX) {
            status = "INVALID (out of physical range)";
            invalidCnt++;
        } else {
            // ── 2. Noise check — O(n) backward scan ─────────────────────────
            const SensorReading* prev = nullptr;
            for (int j = i-1; j >= 0; j--)
                if (sensorStream[j].zoneID == cur.zoneID) { prev=&sensorStream[j]; break; }

            if (prev && fabs(cur.temperature - prev->temperature) >= DELTA) {
                status = "NOISE (spike detected)";
                noiseCnt++;
            }

            // ── 3. Anomaly check — O(1) ─────────────────────────────────────
            if (status == "OK") {
                if (fabs(cur.temperature - TEMP_NORMAL) > THETA ||
                    cur.smoke > SMOKE_FIRE || cur.humidity < HUMIDITY_DRY) {
                    status = "ANOMALY";
                    anomalyCnt++;
                } else {
                    okCnt++;
                }
            }
        }

        cout << "  [" << setw(3)<<i << "] Zone " << setw(2)<<cur.zoneID
             << "  Temp=" << setw(6)<<fixed<<setprecision(1)<<cur.temperature
             << "  Smoke=" << setw(5)<<cur.smoke << "  -> " << status << "\n";
    }

    cout << "\n  Summary — OK:" << okCnt << "  Noise:" << noiseCnt
         << "  Invalid:" << invalidCnt << "  Anomalies:" << anomalyCnt << "\n";
}

// ─── Menu 2.1 — Display 1D Time Series ───────────────────────────────────────
// Prints temperature readings for a selected zone in arrival order with ASCII bar.
// Time complexity: O(n) — single pass over sensorStream
void display1DTimeSeries() {
    int zoneID;
    cout << "\n  Zone ID (0-" << NUM_ZONES-1 << "): ";
    cin  >> zoneID;
    if (zoneID<0||zoneID>=NUM_ZONES) { cout << "  Invalid.\n"; return; }

    cout << "\n  --- 1D Temperature Time Series — Zone " << zoneID << " ---\n\n";
    bool found = false;

    // O(n) scan
    for (int i = 0; i < streamCount; i++) {
        if (sensorStream[i].zoneID != zoneID) continue;
        found = true;
        float t   = sensorStream[i].temperature;
        int   bar = (int)((t / TEMP_MAX_LIMIT) * 40);
        bar = (bar<0)?0:(bar>40?40:bar);
        cout << "  t=" << setw(3)<<sensorStream[i].timestamp
             << " | " << setw(6)<<fixed<<setprecision(1)<<t << "C | "
             << string(bar,'#') << "\n";
    }

    if (!found) cout << "  No readings for Zone " << zoneID << ".\n";
}

// ─── Menu 2.2 — Display 2D Forest Zone Matrix ────────────────────────────────
// Prints A3 (static baseline) and A4 (live terrain) side by side.
// Cells above TEMP_FIRE_RISK are marked with '!'.
// Time complexity: O(n*m) — full grid traversal
void display2DForestMatrix() {
    cout << "\n  --- 2D Forest Zone Matrix ---\n";
    cout << "  A3 = static baseline  |  A4 = live terrain  (! = fire risk)\n\n";

    // O(GRID_ROWS * GRID_COLS) traversal
    for (int r = 0; r < GRID_ROWS; r++) {
        cout << "  A3 |";
        for (int c = 0; c < GRID_COLS; c++)
            cout << setw(6)<<fixed<<setprecision(0)<<forestGrid[r][c];
        cout << "  |  A4 |";
        for (int c = 0; c < GRID_COLS; c++) {
            float v = terrainGrid[r][c];
            cout << setw(5)<<v << (v>TEMP_FIRE_RISK?"!": " ");
        }
        cout << "  |\n";
    }
    cout << "\n  Zone z -> row z/" << GRID_COLS << ", col z%" << GRID_COLS << "\n";
}

// ─── Menu 2.3 — View Zone-wise Conditions ─────────────────────────────────────
// Summarises the most-recent conditions per zone and classifies status.
// Time complexity: O(n*z) — O(n) stream scan per zone, z zones total
void viewZoneConditions() {
    cout << "\n  --- Zone-wise Condition Summary ---\n\n";
    cout << "  " << setw(5)<<"Zone" << setw(10)<<"Temp(C)" << setw(10)<<"Smoke"
         << setw(10)<<"Humidity" << setw(10)<<"Wind" << "  Status\n";
    cout << "  " << string(65,'-') << "\n";

    bool anyData = false;
    for (int z = 0; z < NUM_ZONES; z++) {
        const SensorReading* r = getLatestForZone(z); // O(n)
        if (!r) continue;
        anyData = true;

        string status = "NORMAL";
        if (r->temperature>TEMP_FIRE_RISK || r->smoke>SMOKE_FIRE)
            status = "FIRE RISK";
        else if (r->humidity < HUMIDITY_DRY)
            status = "DRY / CAUTION";
        else if (fabs(r->temperature - TEMP_NORMAL) > THETA)
            status = "ANOMALY";

        cout << "  " << setw(5)<<z
             << setw(10)<<fixed<<setprecision(1)<<r->temperature
             << setw(10)<<r->smoke << setw(10)<<r->humidity
             << setw(10)<<r->windSpeed << "  " << status << "\n";
    }
    if (!anyData) cout << "  No data yet. Add sensor readings first.\n";
}

// ─── Menu 4.1 — Detect Fire Risk ─────────────────────────────────────────────
// Applies threshold rules (Section 2.1.3) to all zones and computes decision
// score per zone using the formula from Section 2.4.1:
//   Score = w1*fire + w2*smoke_norm + w3*temp_norm
// If Score > DECISION_THRESHOLD → fire alert.
//
// Time complexity: O(n*z) — O(n) scan per zone to find latest reading
void detectFireRisk() {
    cout << "\n  --- Fire Risk Detection ---\n";
    cout << "  Rules: Temp>" << TEMP_FIRE_RISK << "C  OR  Smoke>"
         << SMOKE_FIRE << "  OR  Humidity<" << HUMIDITY_DRY << "%\n\n";
    if (streamCount == 0) { cout << "  No data.\n"; return; }

    bool anyRisk = false;
    for (int z = 0; z < NUM_ZONES; z++) {
        const SensorReading* r = getLatestForZone(z); // O(n)
        if (!r) continue;

        // Normalise to [0,1] — O(1)
        float normTemp  = r->temperature / TEMP_MAX_LIMIT;
        float normSmoke = r->smoke       / SMOKE_MAX_LIMIT;
        float normFire  = (r->temperature > TEMP_FIRE_RISK) ? 1.0f : 0.0f;

        // Decision score formula (Section 2.4.1) — O(1)
        float score = W_FIRE*normFire + W_SMOKE*normSmoke + W_TEMP*normTemp;

        if (score > DECISION_THRESHOLD || r->humidity < HUMIDITY_DRY) {
            anyRisk = true;
            cout << "  [ALERT] Zone " << z
                 << "  Temp=" << fixed<<setprecision(1)<<r->temperature
                 << "  Smoke=" << r->smoke
                 << "  Hum=" << r->humidity
                 << "  Score=" << setprecision(2)<<score << " -> ";

            if (r->temperature>TEMP_FIRE_RISK && r->smoke>SMOKE_FIRE)
                cout << "MAJOR FIRE RISK\n";
            else if (r->temperature > TEMP_FIRE_RISK)
                cout << "HIGH TEMPERATURE\n";
            else if (r->smoke > SMOKE_FIRE)
                cout << "HIGH SMOKE\n";
            else
                cout << "DRY CONDITION\n";
        }
    }
    if (!anyRisk) cout << "  All zones within safe limits.\n";
}

// ─── Menu 4.2 — Trigger Emergency Alert ──────────────────────────────────────
// Finds the hottest zone in A2, maps it to the terrain grid (A4), and applies
// spatial interpolation for adjacent cells.
//
// Interpolation formula (Section 2.1.3): val = (top+bottom+left+right) / 4
// Boundary detection: flag if |hotspot - neighbour| > 15 C
//
// Time complexity:
//   Find worst zone    : O(n) — full stream scan
//   Adjacent estimate  : O(1) per neighbour cell (4 neighbours max)
void triggerEmergencyAlert() {
    cout << "\n  --- Emergency Alert System ---\n";
    if (streamCount == 0) { cout << "  No sensor data.\n"; return; }

    // Find zone with highest temperature — O(n)
    int   worstZone = -1;
    float worstTemp = -9999.0f;
    for (int i = 0; i < streamCount; i++)
        if (sensorStream[i].temperature > worstTemp) {
            worstTemp = sensorStream[i].temperature;
            worstZone = sensorStream[i].zoneID;
        }

    if (worstZone < 0 || worstTemp <= TEMP_FIRE_RISK) {
        cout << "  No zone exceeds fire threshold (" << TEMP_FIRE_RISK << "C).\n";
        cout << "  Highest: " << fixed<<setprecision(1)<<worstTemp
             << "C in Zone " << worstZone << "\n";
        return;
    }

    cout << "\n  *** EMERGENCY ALERT ***\n";
    cout << "  Origin zone : " << worstZone << "\n";
    cout << "  Temperature : " << fixed<<setprecision(1)<<worstTemp << "C\n";

    // Map to grid — O(1)
    int row = worstZone / GRID_COLS;
    int col = worstZone % GRID_COLS;
    cout << "  Grid cell   : row=" << row << " col=" << col << "\n\n";

    // Spatial interpolation for 4 neighbours — O(1) total
    int dr[] = {-1,1,0,0}, dc[] = {0,0,-1,1};
    const char* dir[] = {"North","South","West","East"};
    float adjSum=0; int adjCnt=0;

    cout << "  Neighbour temperatures (spatial interpolation):\n";
    for (int d = 0; d < 4; d++) {
        int nr=row+dr[d], nc=col+dc[d];
        if (nr>=0&&nr<GRID_ROWS&&nc>=0&&nc<GRID_COLS) {
            float v = terrainGrid[nr][nc];
            adjSum += v; adjCnt++;
            cout << "    " << dir[d] << " (zone " << (nr*GRID_COLS+nc)
                 << "): " << fixed<<setprecision(1)<<v << "C\n";
        }
    }

    if (adjCnt > 0)
        cout << "\n  Interpolated estimate: "
             << fixed<<setprecision(1)<<(adjSum/adjCnt) << "C\n";

    // Boundary detection — O(1) per neighbour
    cout << "\n  Boundary detection (>15C difference):\n";
    bool anyBound = false;
    for (int d = 0; d < 4; d++) {
        int nr=row+dr[d], nc=col+dc[d];
        if (nr>=0&&nr<GRID_ROWS&&nc>=0&&nc<GRID_COLS) {
            float diff = fabs(worstTemp - terrainGrid[nr][nc]);
            if (diff > 15.0f) {
                anyBound = true;
                cout << "    BOUNDARY -> " << dir[d]
                     << "  dTemp=" << fixed<<setprecision(1)<<diff << "C\n";
            }
        }
    }
    if (!anyBound) cout << "    No sharp boundaries detected.\n";

    cout << "\n  Recommended: add emergency task to Q3 (Menu 5.3).\n";
    cout << "  Recommended: run BFS fire-spread simulation (Menu 7.3).\n";
}

// ─── Monitoring Getter ────────────────────────────────────────────────────────
int getArrayUsage() {
    return streamCount;
}