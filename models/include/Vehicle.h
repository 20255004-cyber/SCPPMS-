#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>

class Vehicle {
private:
    std::string vehicleId;
    std::string licensePlate; // Unique string
    std::string make;
    std::string model;
    std::string color;
    std::string ownerId;      // FK to User (userId)
    std::string registrationStatus; // e.g., "Pending", "Approved", "Revoked"

public:
    Vehicle(const std::string& vId, const std::string& plate, const std::string& make,
            const std::string& model, const std::string& col, const std::string& ownerId,
            const std::string& status = "Approved");

    std::string getVehicleId() const;
    std::string getLicensePlate() const;
    std::string getMake() const;
    std::string getModel() const;
    std::string getColor() const;
    std::string getOwnerId() const;
    std::string getRegistrationStatus() const;

    void setRegistrationStatus(const std::string& status);
    void displayVehicle() const;

    static bool isValidLicensePlate(const std::string& plate);
};

#endif // VEHICLE_H
