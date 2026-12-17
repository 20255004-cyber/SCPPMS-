#ifndef VIOLATION_H
#define VIOLATION_H

#include "EnforcementRecord.h"
#include <string>

// A parking violation recorded by a Security Officer (UC-12, FR7).
class Violation : public EnforcementRecord {
private:
    std::string plateNumber;
    std::string vehicleId;     // empty if the vehicle is not registered
    std::string ownerId;       // empty if the owner is unknown
    std::string type;          // e.g. "No Permit", "Wrong Zone"
    std::string location;      // zone or place on campus
    std::string photoPath;
    std::string dateTime;      // "YYYY-MM-DD HH:MM"

public:
    static const std::string RECORDED;
    static const std::string OWNER_NOTIFIED;

    Violation(const std::string& id, const std::string& plateNumber,
              const std::string& vehicleId, const std::string& ownerId,
              const std::string& type, const std::string& location,
              const std::string& photoPath, const std::string& dateTime,
              const std::string& status = RECORDED);

    std::string getPlateNumber() const;
    std::string getVehicleId() const;
    std::string getOwnerId() const;
    std::string getType() const;
    std::string getLocation() const;
    std::string getPhotoPath() const;
    std::string getDateTime() const;
    bool hasOwner() const;

    // From the class diagram
    bool record();               // false if a required detail is missing (UC-12 A1)
    std::string notifyOwner();   // returns the message, or "" if there is no owner (UC-12 A2)

    void display() const override;
    std::string toCsv() const override;
    static std::string csvHeader();
};

#endif // VIOLATION_H
