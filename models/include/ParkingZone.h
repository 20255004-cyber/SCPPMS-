/**
 * file ParkingZone.h
 * brief Declares the ParkingZone model class representing a designated parking
 *        area on campus, its capacity limits, role restrictions, and associated spaces.
 */

#ifndef PARKING_ZONE_H
#define PARKING_ZONE_H

#include <string>
#include <vector>
#include "ParkingSpace.h"

class ParkingZone {
private:
    std::string zoneId;
    std::string zoneName;
    std::string allowedRole; // e.g., "STUDENT", "STAFF", "VISITOR", "ALL"
    int totalCapacity;
    int availableSpaces;
    std::vector<ParkingSpace> spaces;

public:
    // Constructors
    ParkingZone();
    ParkingZone(const std::string& zoneId,
                const std::string& zoneName,
                const std::string& allowedRole,
                int totalCapacity,
                int availableSpaces);

    // Getters
    std::string getZoneId() const;
    std::string getZoneName() const;
    std::string getAllowedRole() const;
    int getTotalCapacity() const;
    int getAvailableSpaces() const;
    const std::vector<ParkingSpace>& getSpaces() const;

    // Setters
    void setZoneName(const std::string& newName);
    void setAllowedRole(const std::string& newRole);
    void setTotalCapacity(int capacity);
    void setAvailableSpaces(int count);

    // Space Management & Business Logic
    void addSpace(const ParkingSpace& space);
    bool updateSpaceStatus(const std::string& spaceId, SpaceStatus newStatus);
    ParkingSpace* findSpaceById(const std::string& spaceId);
    ParkingSpace* findFirstAvailableSpace();

    // Recalculates availableSpaces based on the current spaces list
    void recalculateAvailability();
    bool hasAvailableSpace() const;
    bool isRoleAllowed(const std::string& userRole) const;
};

#endif // PARKING_ZONE_H