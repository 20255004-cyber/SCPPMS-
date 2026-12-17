#include "../include/Violation.h"
#include <iostream>

const std::string Violation::RECORDED = "RECORDED";
const std::string Violation::OWNER_NOTIFIED = "OWNER_NOTIFIED";

Violation::Violation(const std::string& id, const std::string& plateNumber,
                     const std::string& vehicleId, const std::string& ownerId,
                     const std::string& type, const std::string& location,
                     const std::string& photoPath, const std::string& dateTime,
                     const std::string& status)
    : EnforcementRecord(id, status),
      plateNumber(plateNumber), vehicleId(vehicleId), ownerId(ownerId),
      type(type), location(location), photoPath(photoPath), dateTime(dateTime) {}

std::string Violation::getPlateNumber() const { return plateNumber; }
std::string Violation::getVehicleId() const { return vehicleId; }
std::string Violation::getOwnerId() const { return ownerId; }
std::string Violation::getType() const { return type; }
std::string Violation::getLocation() const { return location; }
std::string Violation::getPhotoPath() const { return photoPath; }
std::string Violation::getDateTime() const { return dateTime; }
bool Violation::hasOwner() const { return !isBlank(ownerId); }

bool Violation::record() {
    if (isBlank(plateNumber) || isBlank(type) || isBlank(location) || isBlank(dateTime)) {
        return false;
    }
    setStatus(RECORDED);
    return true;
}

std::string Violation::notifyOwner() {
    if (!hasOwner()) {
        return "";
    }
    setStatus(OWNER_NOTIFIED);
    return "Parking violation " + getId() + " (" + type + ") was recorded for your vehicle "
           + plateNumber + " at " + location + " on " + dateTime + ".";
}

void Violation::display() const {
    std::cout << "Violation " << getId()
              << " | " << type
              << " | Plate: " << plateNumber
              << " | Location: " << location
              << " | " << dateTime
              << " | Status: " << getStatus() << "\n";
}

std::string Violation::toCsv() const {
    return getId() + "," + clean(plateNumber) + "," + clean(vehicleId) + "," + clean(ownerId) + ","
           + clean(type) + "," + clean(location) + "," + clean(photoPath) + ","
           + clean(dateTime) + "," + getStatus();
}

std::string Violation::csvHeader() {
    return "violation_id,plate_number,vehicle_id,owner_id,type,location,photo_path,date_time,status";
}
