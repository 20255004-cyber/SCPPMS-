/**
 * file DatabaseManager.h
 * brief Declares the DatabaseManager controller class responsible for SQLite
 *        connection lifecycle, schema initialization, and CRUD operations for
 *        parking zones, spaces, authorizations, and gate entries.
 */

#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <string>
#include <vector>
#include "../../libs/sqlite/sqlite3.h"
#include "../../models/include/ParkingZone.h"
#include "../../models/include/ParkingSpace.h"
#include "../../models/include/GateEntry.h"

class DatabaseManager {
private:
    sqlite3* db;
    std::string dbPath;
    bool connected;

public:
    // Constructors & Destructor
    explicit DatabaseManager(const std::string& dbPath = "database/CampusParking.db");
    ~DatabaseManager();

    // Connection & Schema Initialization
    bool connect();
    void disconnect();
    bool isConnected() const;
    bool initializeSchema(const std::string& schemaFilePath = "database/schema.sql");
    bool executeQuery(const std::string& sql);

    // ParkingZone & ParkingSpace Operations
    std::vector<ParkingZone> getAllZones();
    std::vector<ParkingSpace> getSpacesByZone(const std::string& zoneId);
    bool updateSpaceStatus(const std::string& spaceId, SpaceStatus newStatus);
    bool syncZoneAvailability(const std::string& zoneId);

    // GateEntry & Authorization Operations
    bool isPlateAuthorized(const std::string& plateNumber, std::string& outZoneId);
    bool logGateEntry(GateEntry& entry);
    bool logGateExit(const std::string& plateNumber);
    std::vector<GateEntry> getRecentGateEntries(int limit = 10);
};

#endif // DATABASE_MANAGER_H