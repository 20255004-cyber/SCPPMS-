/**
 * file ParkingSpace.h
 * brief Declares the ParkingSpace model class and SpaceStatus enum representing
 *        an individual parking spot, its sensor mapping, and occupancy state.
 */

#ifndef PARKING_SPACE_H
#define PARKING_SPACE_H

#include <string>

// Represents the current occupancy or operational state of a parking space
enum class SpaceStatus {
    AVAILABLE,
    OCCUPIED,
    RESERVED,
    MAINTENANCE
};

class ParkingSpace {
private:
    std::string spaceId;
    std::string zoneId;
    std::string spaceNumber;
    SpaceStatus status;
    std::string sensorId;
    std::string lastUpdated;

public:
    // Constructors
    ParkingSpace();
    ParkingSpace(const std::string& spaceId,
                 const std::string& zoneId,
                 const std::string& spaceNumber,
                 SpaceStatus status = SpaceStatus::AVAILABLE,
                 const std::string& sensorId = "",
                 const std::string& lastUpdated = "");

    // Getters
    std::string getSpaceId() const;
    std::string getZoneId() const;
    std::string getSpaceNumber() const;
    SpaceStatus getStatus() const;
    std::string getSensorId() const;
    std::string getLastUpdated() const;

    // Setters
    void setStatus(SpaceStatus newStatus);
    void setSensorId(const std::string& newSensorId);
    void setLastUpdated(const std::string& timestamp);

    // Core Business Logic
    bool isAvailable() const;
    void occupy();
    void vacate();
    void reserve();

    // Helper methods for converting between SpaceStatus enum and database strings
    static std::string statusToString(SpaceStatus status);
    static SpaceStatus stringToStatus(const std::string& statusStr);
};

#endif // PARKING_SPACE_H