/**
 * file ParkingSpace.cpp
 * brief Implements the ParkingSpace model class methods, state transitions,
 *        and string-to-enum conversions for database persistence.
 */

#include "../include/ParkingSpace.h"
#include <algorithm>
#include <cctype>

using namespace std;

// Default constructor
ParkingSpace::ParkingSpace()
    : spaceId(""), zoneId(""), spaceNumber(""),
      status(SpaceStatus::AVAILABLE), sensorId(""), lastUpdated("") {}

// Parameterized constructor
ParkingSpace::ParkingSpace(const string& spaceId,
                           const string& zoneId,
                           const string& spaceNumber,
                           SpaceStatus status,
                           const string& sensorId,
                           const string& lastUpdated)
    : spaceId(spaceId), zoneId(zoneId), spaceNumber(spaceNumber),
      status(status), sensorId(sensorId), lastUpdated(lastUpdated) {}

// Getters
string ParkingSpace::getSpaceId() const {
    return spaceId;
}

string ParkingSpace::getZoneId() const {
    return zoneId;
}

string ParkingSpace::getSpaceNumber() const {
    return spaceNumber;
}

SpaceStatus ParkingSpace::getStatus() const {
    return status;
}

string ParkingSpace::getSensorId() const {
    return sensorId;
}

string ParkingSpace::getLastUpdated() const {
    return lastUpdated;
}

// Setters
void ParkingSpace::setStatus(SpaceStatus newStatus) {
    status = newStatus;
}

void ParkingSpace::setSensorId(const string& newSensorId) {
    sensorId = newSensorId;
}

void ParkingSpace::setLastUpdated(const string& timestamp) {
    lastUpdated = timestamp;
}

// Core Business Logic
bool ParkingSpace::isAvailable() const {
    return status == SpaceStatus::AVAILABLE;
}

void ParkingSpace::occupy() {
    if (status == SpaceStatus::AVAILABLE || status == SpaceStatus::RESERVED) {
        status = SpaceStatus::OCCUPIED;
    }
}

void ParkingSpace::vacate() {
    if (status == SpaceStatus::OCCUPIED || status == SpaceStatus::RESERVED) {
        status = SpaceStatus::AVAILABLE;
    }
}

void ParkingSpace::reserve() {
    if (status == SpaceStatus::AVAILABLE) {
        status = SpaceStatus::RESERVED;
    }
}

// Convert SpaceStatus enum to uppercase string for SQLite storage
string ParkingSpace::statusToString(SpaceStatus status) {
    switch (status) {
        case SpaceStatus::AVAILABLE:   return "AVAILABLE";
        case SpaceStatus::OCCUPIED:    return "OCCUPIED";
        case SpaceStatus::RESERVED:    return "RESERVED";
        case SpaceStatus::MAINTENANCE: return "MAINTENANCE";
        default:                       return "AVAILABLE";
    }
}

// Convert string from SQLite back to SpaceStatus enum
SpaceStatus ParkingSpace::stringToStatus(const string& statusStr) {
    string upperStr = statusStr;
    transform(upperStr.begin(), upperStr.end(), upperStr.begin(), ::toupper);

    if (upperStr == "OCCUPIED")    return SpaceStatus::OCCUPIED;
    if (upperStr == "RESERVED")    return SpaceStatus::RESERVED;
    if (upperStr == "MAINTENANCE") return SpaceStatus::MAINTENANCE;
    return SpaceStatus::AVAILABLE;
}
