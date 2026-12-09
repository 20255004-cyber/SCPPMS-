/**
 * file ParkingSensorSystem.cpp
 * brief Implements the ParkingSensorSystem controller class methods, including
 *        sensor synchronization cycles, automated gate entry/exit processing,
 *        and barrier state management.
 */

#include "../include/ParkingSensorSystem.h"
#include <iostream>

using namespace std;

// Constructor
ParkingSensorSystem::ParkingSensorSystem(DatabaseManager* dbManager, int syncIntervalSeconds)
    : dbManager(dbManager), syncIntervalSeconds(syncIntervalSeconds), gateBarrierOpen(false) {}

// Initializes the sensor system by syncing zones and spaces from the database
bool ParkingSensorSystem::initialize() {
    if (dbManager == nullptr) {
        cerr << "[ParkingSensorSystem] Error: DatabaseManager pointer is null." << endl;
        return false;
    }

    if (!dbManager->isConnected() && !dbManager->connect()) {
        cerr << "[ParkingSensorSystem] Error: Could not connect to database." << endl;
        return false;
    }

    runSyncCycle();
    return true;
}

// Executes the periodic 30-second sensor synchronization cycle
void ParkingSensorSystem::runSyncCycle() {
    if (dbManager == nullptr) return;

    // Refresh cached zones and spaces from SQLite to reflect latest sensor states
    cachedZones = dbManager->getAllZones();

    for (auto& zone : cachedZones) {
        zone.recalculateAvailability();
        dbManager->syncZoneAvailability(zone.getZoneId());
    }

    cout << "[ParkingSensorSystem] Sync cycle completed (" << syncIntervalSeconds << "s interval). Zones synced: "
         << cachedZones.size() << endl;
}

// Updates a specific parking space based on a real-time sensor reading
void ParkingSensorSystem::updateSensorReading(const string& spaceId, bool isVehicleDetected) {
    if (dbManager == nullptr) return;

    SpaceStatus newStatus = isVehicleDetected ? SpaceStatus::OCCUPIED : SpaceStatus::AVAILABLE;

    if (dbManager->updateSpaceStatus(spaceId, newStatus)) {
        for (auto& zone : cachedZones) {
            if (zone.updateSpaceStatus(spaceId, newStatus)) {
                break;
            }
        }
    }
}

// Processes an incoming vehicle at a campus gate
bool ParkingSensorSystem::processVehicleEntry(const string& plateNumber, const string& gateName) {
    if (dbManager == nullptr) return false;

    string authorizedZoneId;
    bool isAuthorized = dbManager->isPlateAuthorized(plateNumber, authorizedZoneId);

    // Case 1: Vehicle has no active permit or approved visitor pass
    if (!isAuthorized) {
        GateEntry deniedEntry(plateNumber, gateName, false, "No active permit or valid visitor pass");
        dbManager->logGateEntry(deniedEntry);
        closeBarrier();
        cout << "[Gate: " << gateName << "] Access DENIED for " << plateNumber
             << " (Unauthorized)." << endl;
        return false;
    }

    // Refresh zones before checking capacity
    runSyncCycle();

    // Case 2: Find the authorized zone and assign an available space
    for (auto& zone : cachedZones) {
        if (zone.getZoneId() == authorizedZoneId) {
            ParkingSpace* availableSpace = zone.findFirstAvailableSpace();

            if (availableSpace == nullptr || !zone.hasAvailableSpace()) {
                GateEntry fullEntry(plateNumber, gateName, false, "Authorized zone is at full capacity");
                dbManager->logGateEntry(fullEntry);
                closeBarrier();
                cout << "[Gate: " << gateName << "] Access DENIED for " << plateNumber
                     << " (Zone " << authorizedZoneId << " Full)." << endl;
                return false;
            }

            // Reserve/occupy the assigned space and grant gate entry
            string assignedSpaceId = availableSpace->getSpaceId();
            string assignedSpaceNum = availableSpace->getSpaceNumber();

            dbManager->updateSpaceStatus(assignedSpaceId, SpaceStatus::OCCUPIED);
            zone.updateSpaceStatus(assignedSpaceId, SpaceStatus::OCCUPIED);

            GateEntry grantedEntry(plateNumber, gateName, true, "");
            dbManager->logGateEntry(grantedEntry);

            openBarrier();
            cout << "[Gate: " << gateName << "] Access GRANTED for " << plateNumber
                 << " -> Assigned Space: " << assignedSpaceNum << " (" << authorizedZoneId << ")" << endl;
            return true;
        }
    }

    // Case 3: Authorized zone ID was not found in the system
    GateEntry errorEntry(plateNumber, gateName, false, "Assigned parking zone not found");
    dbManager->logGateEntry(errorEntry);
    closeBarrier();
    return false;
}

// Processes a departing vehicle at a campus gate
bool ParkingSensorSystem::processVehicleExit(const string& plateNumber, const string& spaceId) {
    if (dbManager == nullptr) return false;

    bool exitLogged = dbManager->logGateExit(plateNumber);
    if (!exitLogged) {
        cerr << "[ParkingSensorSystem] Warning: No active entry record found for plate " << plateNumber << endl;
    }

    // Free the parking space if a spaceId was reported by the sensor/gate
    if (!spaceId.empty()) {
        updateSensorReading(spaceId, false);
    }

    runSyncCycle();
    openBarrier();
    cout << "[Gate Exit] Vehicle " << plateNumber << " exited. Barrier opened." << endl;
    return exitLogged;
}

// Gate Barrier Controls & Status
void ParkingSensorSystem::openBarrier() {
    gateBarrierOpen = true;
}

void ParkingSensorSystem::closeBarrier() {
    gateBarrierOpen = false;
}

bool ParkingSensorSystem::isBarrierOpen() const {
    return gateBarrierOpen;
}

// Getters for View / Monitoring
const vector<ParkingZone>& ParkingSensorSystem::getCachedZones() const {
    return cachedZones;
}

int ParkingSensorSystem::getSyncIntervalSeconds() const {
    return syncIntervalSeconds;
}

