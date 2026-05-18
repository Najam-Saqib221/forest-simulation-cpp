// shared constants, thresholds, and data structures for the IFAMDS system.
#ifndef GLOBALS_H
#define GLOBALS_H
#include <string>

// ─── System dimensions ────────────────────────────────────────────────────────

const int NUM_ZONES        = 10;   // total number of forest zones
const int GRID_ROWS        = 5;    // rows in 2D forest grid matrix (A3)
const int GRID_COLS        = 5;    // columns in 2D forest grid matrix (A3)
const int SENSOR_STREAM_CAP = 100; // max readings in dynamic sensor array (A2)
const int TABLE_SIZE       = 11;   // hash table size (prime: to avoid clustering/collisions)
const int CACHE_SIZE       = 5;    // number of slots in fast retrieval cache (H3)
const int QUEUE_CAPACITY   = 50;   // max tasks per queue instance
const int MAX_EVENTS       = 200;  // max events storable across linked list streams
const int MAX_TREE_CHILDREN = 4;   // max children per tree node (N, S, E, W sub-zones)

// ─── Environmental thresholds (Section 2.1.3) ─────────────────────────────────

const float TEMP_NORMAL    = 25.0f;  // baseline normal temperature (°C)
const float TEMP_FIRE_RISK = 45.0f;  // temperature above this means fire risk anomaly
const float TEMP_MAX_LIMIT = 100.0f; // physical sensor upper limit (invalid if exceeded)
const float TEMP_MIN_LIMIT = -10.0f; // physical sensor lower limit (invalid if below)

const float SMOKE_NORMAL   = 0.0f;   // baseline smoke level
const float SMOKE_FIRE     = 70.0f;  // smoke above this means possible fire
const float SMOKE_MAX_LIMIT = 100.0f;

const float HUMIDITY_NORMAL = 60.0f; // baseline humidity (%)
const float HUMIDITY_DRY    = 20.0f; // humidity below this means dry/danger condition
const float HUMIDITY_MIN    = 0.0f;
const float HUMIDITY_MAX    = 100.0f;

// for linked lists
// ─── Anomaly and noise detection (Sections 2.2.1, 2.2.2) ─────────────────────

const float DELTA          = 5.0f;  // max allowed change between consecutive readings
                                     // |value_i - value_(i-1)| >= DELTA indicates noise
const float THETA          = 15.0f; // anomaly threshold
                                     // |value_current - value_normal| > THETA 
const float EPSILON        = 1.0f;  // stability threshold
                                     // |value_t - value_(t-1)| < EPSILON indicates stability

// ─── Decision scoring weights (Section 2.4.1) ─────────────────────────────────

const float W_FIRE         = 0.4f;  // weight for fire signal in decision score
const float W_SMOKE        = 0.3f;  // weight for smoke in decision score
const float W_TEMP         = 0.3f;  // weight for temperature in decision score
const float DECISION_THRESHOLD = 0.6f; // score above this will trigger emergency action

// ─── Risk and escalation thresholds (Section 2.4.2) ──────────────────────────

const float LOCAL_RISK_THRESHOLD    = 0.6f; // T10: activate local response
const float FIRE_SPREAD_THRESHOLD   = 0.5f; // T11: escalate to regional alert
const float GLOBAL_RISK_THRESHOLD   = 2.0f; // T12: sum of zone risks → global alert

// ─── Graph / path costs (Section 2.5.3) ───────────────────────────────────────

const int   PATH_BLOCKED   = 9999;  // sentinel value for an impassable route

// ─── Monitoring / performance (Section 2.7) ───────────────────────────────────

const int   PROCESSING_CAPACITY  = 20;   // max tasks a module handles per cycle
const float BOTTLENECK_MULTIPLIER = 2.0f; // flag module if latency > 2x average

// ─── Terrain risk weights (Section 2.4.2 T3) ──────────────────────────────────

const float W_SLOPE    = 1.0f / 3.0f;
const float W_DRYNESS  = 1.0f / 3.0f;
const float W_DENSITY  = 1.0f / 3.0f;

// ─── Shared data structures ───────────────────────────────────────────────────

// A single sensor reading attached to a zone and timestamp
struct SensorReading {
    int   zoneID;
    float temperature;
    float smoke;
    float humidity;
    float windSpeed;
    int   timestamp;  // simple integer counter representing arrival order
};

// A time-stamped event record used across all linked list layers (Section 2.2)
struct Event {
    float value;
    int   timestamp;
    int   zoneID;
};

// A task unit used by the queue scheduling engine (Section 2.3)
struct Task {
    int         taskID;
    int         priority;   // higher number = higher urgency
    std::string type;       // "routine", "surveillance", "emergency", "decision"
    SensorReading data;
};

// A zone node used in graph representations (Section 2.5)
struct Zone {
    int   id;
    float fireLevel;
    float smokeLevel;
    float temperature;
    bool  isBlocked;
};

#endif