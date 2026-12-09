/**
 * file GateEntry.cpp
 * brief Implements the GateEntry model class methods for managing vehicle
 *        gate entry/exit records and access status.
 */

#include "../include/GateEntry.h"

using namespace std;

// Default constructor
GateEntry::GateEntry()
    : entryId(0), plateNumber(""), gateName(""),
      entryTime(""), exitTime(""), accessGranted(false), denialReason("") {}

// Parameterized constructor
GateEntry::GateEntry(const string& plateNumber,
                     const string& gateName,
                     bool accessGranted,
                     const string& denialReason,
                     const string& entryTime,
                     const string& exitTime,
                     int entryId)
    : entryId(entryId), plateNumber(plateNumber), gateName(gateName),
      entryTime(entryTime), exitTime(exitTime),
      accessGranted(accessGranted), denialReason(denialReason) {}

// Getters
int GateEntry::getEntryId() const {
    return entryId;
}

string GateEntry::getPlateNumber() const {
    return plateNumber;
}

string GateEntry::getGateName() const {
    return gateName;
}

string GateEntry::getEntryTime() const {
    return entryTime;
}

string GateEntry::getExitTime() const {
    return exitTime;
}

bool GateEntry::isAccessGranted() const {
    return accessGranted;
}

string GateEntry::getDenialReason() const {
    return denialReason;
}

// Setters
void GateEntry::setEntryId(int id) {
    entryId = id;
}

void GateEntry::setExitTime(const string& timestamp) {
    exitTime = timestamp;
}

void GateEntry::setAccessGranted(bool granted) {
    accessGranted = granted;
}

void GateEntry::setDenialReason(const string& reason) {
    denialReason = reason;
}

// Helper methods
bool GateEntry::hasExited() const {
    return !exitTime.empty();
}