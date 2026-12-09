/**
 * file DatabaseManager.cpp
 * brief Implements the DatabaseManager controller class methods using the
 *        SQLite3 C API with prepared statements for safe database operations.
 */

#include "../include/DatabaseManager.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

// Constructor
DatabaseManager::DatabaseManager(const string& dbPath)
    : db(nullptr), dbPath(dbPath), connected(false) {}

// Destructor ensures the SQLite connection is properly closed
DatabaseManager::~DatabaseManager() {
    disconnect();
}

// Opens a connection to the SQLite database file
bool DatabaseManager::connect() {
    if (connected) return true;

    int rc = sqlite3_open(dbPath.c_str(), &db);
    if (rc != SQLITE_OK) {
        cerr << "[DatabaseManager] Error opening database: " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        db = nullptr;
        return false;
    }

    // Mark as connected BEFORE running PRAGMA to prevent recursive connect() calls
    connected = true;
    executeQuery("PRAGMA foreign_keys = ON;");
    return true;
}

// Closes the active SQLite connection
void DatabaseManager::disconnect() {
    if (db != nullptr) {
        sqlite3_close(db);
        db = nullptr;
        connected = false;
    }
}

bool DatabaseManager::isConnected() const {
    return connected;
}

// Reads and executes the SQL schema file to create tables and seed initial data
bool DatabaseManager::initializeSchema(const string& schemaFilePath) {
    if (!connected && !connect()) return false;

    ifstream file(schemaFilePath);
    if (!file.is_open()) {
        cerr << "[DatabaseManager] Failed to open schema file: " << schemaFilePath << endl;
        return false;
    }

    stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return executeQuery(buffer.str());
}

// Executes raw SQL commands that do not return rows
bool DatabaseManager::executeQuery(const string& sql) {
    if (!connected && !connect()) return false;

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        cerr << "[DatabaseManager] SQL Error: " << (errMsg ? errMsg : "Unknown error") << endl;
        sqlite3_free(errMsg);
        return false;
    }
    return true;
}

// Retrieves all parking zones along with their nested spaces
vector<ParkingZone> DatabaseManager::getAllZones() {
    vector<ParkingZone> zones;
    if (!connected && !connect()) return zones;

    const char* sql = "SELECT zone_id, zone_name, allowed_role, total_capacity, available_spaces FROM parking_zones;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            string id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            string role = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            int total = sqlite3_column_int(stmt, 3);
            int avail = sqlite3_column_int(stmt, 4);

            ParkingZone zone(id, name, role, total, avail);
            vector<ParkingSpace> zoneSpaces = getSpacesByZone(id);
            for (const auto& sp : zoneSpaces) {
                zone.addSpace(sp);
            }
            zones.push_back(zone);
        }
    }
    sqlite3_finalize(stmt);
    return zones;
}

// Retrieves all parking spaces belonging to a specific zone
vector<ParkingSpace> DatabaseManager::getSpacesByZone(const string& zoneId) {
    vector<ParkingSpace> spaces;
    if (!connected && !connect()) return spaces;

    const char* sql = "SELECT space_id, zone_id, space_number, status, COALESCE(sensor_id, ''), COALESCE(last_updated, '') "
                      "FROM parking_spaces WHERE zone_id = ?;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, zoneId.c_str(), -1, SQLITE_TRANSIENT);

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            string spId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            string zId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            string spNum = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            string statusStr = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            string sensId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            string updated = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));

            spaces.emplace_back(spId, zId, spNum, ParkingSpace::stringToStatus(statusStr), sensId, updated);
        }
    }
    sqlite3_finalize(stmt);
    return spaces;
}

// Updates a single space's status and refreshes its parent zone's available count
bool DatabaseManager::updateSpaceStatus(const string& spaceId, SpaceStatus newStatus) {
    if (!connected && !connect()) return false;

    const char* updateSql = "UPDATE parking_spaces SET status = ?, last_updated = CURRENT_TIMESTAMP WHERE space_id = ?;";
    sqlite3_stmt* stmt = nullptr;
    bool success = false;

    if (sqlite3_prepare_v2(db, updateSql, -1, &stmt, nullptr) == SQLITE_OK) {
        string statusStr = ParkingSpace::statusToString(newStatus);
        sqlite3_bind_text(stmt, 1, statusStr.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, spaceId.c_str(), -1, SQLITE_TRANSIENT);

        if (sqlite3_step(stmt) == SQLITE_DONE) {
            success = true;
        }
    }
    sqlite3_finalize(stmt);

    // Sync parent zone availability if space update succeeded
    if (success) {
        const char* zoneQuery = "SELECT zone_id FROM parking_spaces WHERE space_id = ?;";
        if (sqlite3_prepare_v2(db, zoneQuery, -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, spaceId.c_str(), -1, SQLITE_TRANSIENT);
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                string zId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                sqlite3_finalize(stmt);
                syncZoneAvailability(zId);
                return true;
            }
        }
        sqlite3_finalize(stmt);
    }

    return success;
}

// Recalculates and updates the available_spaces counter for a zone in SQLite
bool DatabaseManager::syncZoneAvailability(const string& zoneId) {
    if (!connected && !connect()) return false;

    const char* sql = "UPDATE parking_zones SET available_spaces = ("
                      "SELECT COUNT(*) FROM parking_spaces WHERE zone_id = ? AND status = 'AVAILABLE'"
                      ") WHERE zone_id = ?;";
    sqlite3_stmt* stmt = nullptr;
    bool success = false;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, zoneId.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, zoneId.c_str(), -1, SQLITE_TRANSIENT);
        success = (sqlite3_step(stmt) == SQLITE_DONE);
    }
    sqlite3_finalize(stmt);
    return success;
}

// Verifies whether a vehicle plate has an active Permit or approved VisitorPass
bool DatabaseManager::isPlateAuthorized(const string& plateNumber, string& outZoneId) {
    if (!connected && !connect()) return false;

    // Check active recurring permits first
    const char* permitSql = "SELECT zone_id FROM permits WHERE plate_number = ? AND status = 'ACTIVE' AND expiry_date > CURRENT_TIMESTAMP LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, permitSql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, plateNumber.c_str(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            outZoneId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            sqlite3_finalize(stmt);
            return true;
        }
    }
    sqlite3_finalize(stmt);

    // Check approved visitor passes valid for today
    const char* passSql = "SELECT zone_id FROM visitor_passes WHERE plate_number = ? AND approval_status = 'APPROVED' AND valid_date = DATE('now') LIMIT 1;";
    if (sqlite3_prepare_v2(db, passSql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, plateNumber.c_str(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            outZoneId = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            sqlite3_finalize(stmt);
            return true;
        }
    }
    sqlite3_finalize(stmt);

    return false;
}

// Inserts a new gate entry attempt into gate_entries and assigns the generated ID
bool DatabaseManager::logGateEntry(GateEntry& entry) {
    if (!connected && !connect()) return false;

    const char* sql = "INSERT INTO gate_entries (plate_number, gate_name, access_granted, denial_reason) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    bool success = false;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, entry.getPlateNumber().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, entry.getGateName().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 3, entry.isAccessGranted() ? 1 : 0);
        sqlite3_bind_text(stmt, 4, entry.getDenialReason().c_str(), -1, SQLITE_TRANSIENT);

        if (sqlite3_step(stmt) == SQLITE_DONE) {
            entry.setEntryId(static_cast<int>(sqlite3_last_insert_rowid(db)));
            success = true;
        }
    }
    sqlite3_finalize(stmt);
    return success;
}

// Records exit_time for the most recent active entry of a given plate number
bool DatabaseManager::logGateExit(const string& plateNumber) {
    if (!connected && !connect()) return false;

    const char* sql = "UPDATE gate_entries SET exit_time = CURRENT_TIMESTAMP "
                      "WHERE entry_id = (SELECT entry_id FROM gate_entries WHERE plate_number = ? AND access_granted = 1 AND exit_time IS NULL ORDER BY entry_time DESC LIMIT 1);";
    sqlite3_stmt* stmt = nullptr;
    bool success = false;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, plateNumber.c_str(), -1, SQLITE_TRANSIENT);
        success = (sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) > 0);
    }
    sqlite3_finalize(stmt);
    return success;
}

// Retrieves the most recent gate logs for monitoring
vector<GateEntry> DatabaseManager::getRecentGateEntries(int limit) {
    vector<GateEntry> entries;
    if (!connected && !connect()) return entries;

    const char* sql = "SELECT entry_id, plate_number, gate_name, COALESCE(entry_time, ''), COALESCE(exit_time, ''), access_granted, COALESCE(denial_reason, '') "
                      "FROM gate_entries ORDER BY entry_id DESC LIMIT ?;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, limit);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            string plate = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            string gate = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            string inTime = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            string outTime = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            bool granted = (sqlite3_column_int(stmt, 5) == 1);
            string reason = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6));

            entries.emplace_back(plate, gate, granted, reason, inTime, outTime, id);
        }
    }
    sqlite3_finalize(stmt);
    return entries;
}