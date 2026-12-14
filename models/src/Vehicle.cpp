#include "Vehicle.h"
#include "../include/Vehicle.h"
#include <iostream>
#include <algorithm>
#include <cctype>

Vehicle::Vehicle(const std::string& vId, const std::string& plate, const std::string& make,
                 const std::string& model, const std::string& col, const std::string& ownerId,
                 const std::string& status)
    : vehicleId(vId), licensePlate(plate), make(make), model(model), color(col), ownerId(ownerId), registrationStatus(status) {}

std::string Vehicle::getVehicleId() const { return vehicleId; }
std::string Vehicle::getLicensePlate() const { return licensePlate; }
std::string Vehicle::getMake() const { return make; }
std::string Vehicle::getModel() const { return model; }
std::string Vehicle::getColor() const { return color; }
std::string Vehicle::getOwnerId() const { return ownerId; }
std::string Vehicle::getRegistrationStatus() const { return registrationStatus; }

void Vehicle::setRegistrationStatus(const std::string& status) { registrationStatus = status; }

void Vehicle::displayVehicle() const {
    std::cout << "Vehicle ID: " << vehicleId 
              << " | Plate: " << licensePlate 
              << " | " << color << " " << make << " " << model 
              << " | Owner ID: " << ownerId 
              << " | Status: " << registrationStatus << "\n";
}

bool Vehicle::isValidLicensePlate(const std::string& plate) {
    if (plate.empty() || plate.length() < 3 || plate.length() > 12) return false;
    for (char c : plate) {
        if (!std::isalnum(c) && c != ' ' && c != '-') return false;
    }
    return true;
}

