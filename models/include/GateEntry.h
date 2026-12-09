/**
 * file GateEntry.h
 * brief Declares the GateEntry model class representing a vehicle entry/exit
 *        log record at a campus gate, including access decision and denial reason.
 */

#ifndef GATE_ENTRY_H
#define GATE_ENTRY_H

#include <string>

class GateEntry {
private:
    int entryId;
    std::string plateNumber;
    std::string gateName;
    std::string entryTime;
    std::string exitTime;
    bool accessGranted;
    std::string denialReason;

public:
    // Constructors
    GateEntry();
    GateEntry(const std::string& plateNumber,
              const std::string& gateName,
              bool accessGranted,
              const std::string& denialReason = "",
              const std::string& entryTime = "",
              const std::string& exitTime = "",
              int entryId = 0);

    // Getters
    int getEntryId() const;
    std::string getPlateNumber() const;
    std::string getGateName() const;
    std::string getEntryTime() const;
    std::string getExitTime() const;
    bool isAccessGranted() const;
    std::string getDenialReason() const;

    // Setters
    void setEntryId(int id);
    void setExitTime(const std::string& timestamp);
    void setAccessGranted(bool granted);
    void setDenialReason(const std::string& reason);

    // Helper methods
    bool hasExited() const;
};

#endif // GATE_ENTRY_H