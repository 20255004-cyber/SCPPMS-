/**
 * file ParkingSensorSystem.h
 * brief Declares the ParkingSensorSystem controller class responsible for
 *        automating gate entry/exit workflows, verifying vehicle authorizations,
 *        assigning parking spaces, and running the 30-second sensor sync cycle.
 */

#ifndef PARKING_SENSOR_SYSTEM_H
#define PARKING_SENSOR_SYSTEM_H

#include <string>
#include <vector>
#include "DatabaseManager.h"
#include "../../models/include/ParkingZone.h"
#include "../../models/include/ParkingSpace.h"
#include "../../models/include/GateEntry.h"

class ParkingSensorSystem {
private:
    DatabaseManager* dbManager;
    std::vector<ParkingZone> cachedZones;
    int syncIntervalSeconds;
    bool gateBarrierOpen;

public:
    // Constructor & Destructor
    explicit ParkingSensorSystem(DatabaseManager* dbManager, int syncIntervalSeconds = 30);
    ~ParkingSensorSystem() = default;

    // Initialization & Synchronization (30-second cycle)
    bool initialize();
    void runSyncCycle();
    void updateSensorReading(const std::string& spaceId, bool isVehicleDetected);

    // Automated Gate Entry & Exit Operations
    bool processVehicleEntry(const std::string& plateNumber, const std::string& gateName);
    bool processVehicleExit(const std::string& plateNumber, const std::string& spaceId = "");

    // Gate Barrier Controls & Status
    void openBarrier();
    void closeBarrier();
    bool isBarrierOpen() const;

    // Getters for View / Monitoring
    const std::vector<ParkingZone>& getCachedZones() const;
    int getSyncIntervalSeconds() const;
};

#endif // PARKING_SENSOR_SYSTEM_H