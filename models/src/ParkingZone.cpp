/**
 * file ParkingZone.cpp
 * brief Implements the ParkingZone model class methods, including space management,
 *        availability recalculation, and role-based access validation.
 */

#include "../include/ParkingZone.h"
#include <algorithm>
#include <cctype>

using namespace std;

// Default constructor
ParkingZone::ParkingZone()
    : zoneId(""), zoneName(""), allowedRole("ALL"),
      totalCapacity(0), availableSpaces(0) {}

// Parameterized constructor
ParkingZone::ParkingZone(const string& zoneId,
                         const string& zoneName,
                         const string& allowedRole,
                         int totalCapacity,
                         int availableSpaces)
    : zoneId(zoneId), zoneName(zoneName), allowedRole(allowedRole),
      totalCapacity(totalCapacity), availableSpaces(availableSpaces) {}

// Getters
string ParkingZone::getZoneId() const {
    return zoneId;
}

string ParkingZone::getZoneName() const {
    return zoneName;
}

string ParkingZone::getAllowedRole() const {
    return allowedRole;
}

int ParkingZone::getTotalCapacity() const {
    return totalCapacity;
}

int ParkingZone::getAvailableSpaces() const {
    return availableSpaces;
}

const vector<ParkingSpace>& ParkingZone::getSpaces() const {
    return spaces;
}

// Setters
void ParkingZone::setZoneName(const string& newName) {
    zoneName = newName;
}

void ParkingZone::setAllowedRole(const string& newRole) {
    allowedRole = newRole;
}

void ParkingZone::setTotalCapacity(int capacity) {
    if (capacity >= 0) {
        totalCapacity = capacity;
    }
}

void ParkingZone::setAvailableSpaces(int count) {
    if (count >= 0 && count <= totalCapacity) {
        availableSpaces = count;
    }
}

// Space Management & Business Logic
void ParkingZone::addSpace(const ParkingSpace& space) {
    spaces.push_back(space);
    recalculateAvailability();
}

bool ParkingZone::updateSpaceStatus(const string& spaceId, SpaceStatus newStatus) {
    ParkingSpace* targetSpace = findSpaceById(spaceId);
    if (targetSpace != nullptr) {
        targetSpace->setStatus(newStatus);
        recalculateAvailability();
        return true;
    }
    return false;
}

ParkingSpace* ParkingZone::findSpaceById(const string& spaceId) {
    for (auto& space : spaces) {
        if (space.getSpaceId() == spaceId) {
            return &space;
        }
    }
    return nullptr;
}

ParkingSpace* ParkingZone::findFirstAvailableSpace() {
    for (auto& space : spaces) {
        if (space.isAvailable()) {
            return &space;
        }
    }
    return nullptr;
}

// Recalculates availableSpaces based on the current spaces vector
void ParkingZone::recalculateAvailability() {
    int count = 0;
    for (const auto& space : spaces) {
        if (space.isAvailable()) {
            count++;
        }
    }
    availableSpaces = count;
}

bool ParkingZone::hasAvailableSpace() const {
    return availableSpaces > 0;
}

bool ParkingZone::isRoleAllowed(const string& userRole) const {
    string upperAllowed = allowedRole;
    string upperUser = userRole;

    transform(upperAllowed.begin(), upperAllowed.end(), upperAllowed.begin(), ::toupper);
    transform(upperUser.begin(), upperUser.end(), upperUser.begin(), ::toupper);

    if (upperAllowed == "ALL") {
        return true;
    }
    return upperAllowed == upperUser;
}