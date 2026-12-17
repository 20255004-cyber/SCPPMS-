#include "../include/SecurityOfficer.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

SecurityOfficer::SecurityOfficer(const std::string& id, const std::string& name,
                                 const std::string& email, const std::string& pwdHash,
                                 const std::string& regDate)
    : User(id, name, email, pwdHash, "Security", regDate),
      officerId(id), receiptCount(0) {}

std::string SecurityOfficer::getOfficerId() const { return officerId; }
std::string SecurityOfficer::getLastMessage() const { return lastMessage; }

void SecurityOfficer::displayInfo() const {
    User::displayInfo();
    std::cout << "  -> Officer ID: " << officerId
              << " | Violations recorded: " << violations.size() << "\n";
}

// ---------------- Violations (UC-12 Report Violation) ----------------

std::string SecurityOfficer::recordViolation(const Vehicle& vehicle, const std::string& type,
                                             const std::string& location,
                                             const std::string& photoPath,
                                             const std::string& dateTime) {
    return addViolation(vehicle.getLicensePlate(), vehicle.getVehicleId(), vehicle.getOwnerId(),
                        type, location, photoPath, dateTime);
}

std::string SecurityOfficer::recordViolationByPlate(const std::string& plateNumber,
                                                    const std::string& type,
                                                    const std::string& location,
                                                    const std::string& photoPath,
                                                    const std::string& dateTime) {
    if (!Vehicle::isValidLicensePlate(plateNumber)) {
        lastMessage = "The plate number is not valid.";
        return "";
    }
    return addViolation(plateNumber, "", "", type, location, photoPath, dateTime);
}

bool SecurityOfficer::verifyAuthorization(const Vehicle& vehicle) const {
    return vehicle.getRegistrationStatus() == "Approved";
}

std::string SecurityOfficer::addViolation(const std::string& plateNumber,
                                          const std::string& vehicleId,
                                          const std::string& ownerId, const std::string& type,
                                          const std::string& location,
                                          const std::string& photoPath,
                                          const std::string& dateTime) {
    std::string when = dateTime;
    if (EnforcementRecord::isBlank(when)) {
        when = currentDateTime();
    }
    if (!isValidDate(when)) {
        lastMessage = "The date must be written as YYYY-MM-DD HH:MM.";
        return "";
    }

    Violation violation(makeId("VIO", static_cast<int>(violations.size()) + 1), plateNumber,
                        vehicleId, ownerId, type, location, photoPath, when);
    if (!violation.record()) {
        lastMessage = "Please enter the plate number, the violation type and the location.";
        return "";
    }

    // The violation generates its fine (class diagram: Violation "generates" Fine).
    std::string issueDate = when.substr(0, 10);
    Fine fine(makeId("FIN", static_cast<int>(fines.size()) + 1), violation.getId(), ownerId,
              Fine::amountForType(type), issueDate, addDays(issueDate, Fine::DAYS_TO_PAY));

    std::string message = violation.notifyOwner();
    if (message.empty()) {
        lastMessage = "Violation " + violation.getId()
                      + " was saved, but the owner could not be notified (vehicle not registered).";
    } else {
        fine.markOwnerNotified();
        notify(ownerId, message + " Fine " + fine.getId() + ": "
                        + Fine::moneyText(fine.getAmount()) + " EGP, due " + fine.getDueDate() + ".");
        lastMessage = "Violation " + violation.getId() + " was saved and the owner was notified.";
    }

    violations.push_back(violation);
    fines.push_back(fine);
    return violation.getId();
}

void SecurityOfficer::notify(const std::string& ownerId, const std::string& message) {
    Notification note;
    note.ownerId = ownerId;
    note.message = message;
    notifications.push_back(note);
}

// ---------------- Fines (UC-09 View Fine Details, UC-10 Pay Fine) ----------------

std::vector<Fine> SecurityOfficer::getFinesForOwner(const std::string& ownerId) const {
    std::vector<Fine> result;
    for (size_t i = 0; i < fines.size(); i++) {
        if (fines[i].getOwnerId() == ownerId) {
            result.push_back(fines[i]);
        }
    }
    return result;
}

bool SecurityOfficer::payFine(const std::string& fineId, const std::string& cardNumber,
                              const std::string& paymentDate) {
    Fine* fine = findFine(fineId);
    if (fine == nullptr) {
        lastMessage = "Fine " + fineId + " was not found.";
        return false;
    }
    if (fine->getStatus() == Fine::PAID) {
        lastMessage = "This fine is already paid.";
        return false;
    }
    if (!fine->canBePaid()) {
        lastMessage = "This fine cannot be paid now (status: " + fine->getStatus() + ").";
        return false;
    }
    if (!isCardAccepted(cardNumber)) {
        lastMessage = "The payment was declined. The fine is still unpaid.";
        return false;
    }

    std::string date = paymentDate;
    if (EnforcementRecord::isBlank(date)) {
        date = currentDateTime().substr(0, 10);
    }
    receiptCount++;
    fine->pay(makeId("RCPT", receiptCount), date);
    notify(fine->getOwnerId(), fine->getReceipt());
    lastMessage = "Payment successful. " + fine->getReceipt();
    return true;
}

int SecurityOfficer::updateOverdueFines(const std::string& today) {
    std::string date = today;
    if (EnforcementRecord::isBlank(date)) {
        date = currentDateTime();
    }
    int count = 0;
    for (size_t i = 0; i < fines.size(); i++) {
        if (fines[i].checkOverdue(date)) {
            count++;
        }
    }
    lastMessage = std::to_string(count) + " fine(s) became overdue.";
    return count;
}

// ---------------- Appeals (UC-11 Submit Fine Appeal, Review Appeals) ----------------

std::string SecurityOfficer::submitAppeal(const std::string& fineId, const std::string& reason,
                                          const std::string& date) {
    Fine* fine = findFine(fineId);
    if (fine == nullptr) {
        lastMessage = "Fine " + fineId + " was not found.";
        return "";
    }
    if (EnforcementRecord::isBlank(reason)) {
        lastMessage = "Please write the reason for the appeal.";
        return "";
    }
    if (fine->getStatus() == Fine::UNDER_REVIEW) {
        lastMessage = "An appeal for this fine is already under review.";
        return "";
    }

    std::string when = date;
    if (EnforcementRecord::isBlank(when)) {
        when = currentDateTime();
    }
    Appeal appeal = fine->submitAppeal(makeId("APL", static_cast<int>(appeals.size()) + 1),
                                       reason, when);
    if (appeal.getId().empty()) {
        lastMessage = "Only unpaid fines can be appealed (status: " + fine->getStatus() + ").";
        return "";
    }

    appeals.push_back(appeal);
    lastMessage = "Appeal " + appeal.getId() + " was sent and is under review.";
    return appeal.getId();
}

std::vector<Appeal> SecurityOfficer::getAppealsUnderReview() const {
    std::vector<Appeal> result;
    for (size_t i = 0; i < appeals.size(); i++) {
        if (appeals[i].getStatus() == Appeal::UNDER_REVIEW) {
            result.push_back(appeals[i]);
        }
    }
    return result;
}

bool SecurityOfficer::reviewAppeal(const std::string& appealId, bool accepted) {
    Appeal* appeal = findAppeal(appealId);
    if (appeal == nullptr) {
        lastMessage = "Appeal " + appealId + " was not found.";
        return false;
    }
    if (!appeal->review(accepted)) {
        lastMessage = "This appeal was already reviewed.";
        return false;
    }

    Fine* fine = findFine(appeal->getFineId());
    if (fine != nullptr) {
        fine->applyAppealDecision(accepted);
    }

    if (accepted) {
        lastMessage = "Appeal " + appealId + " was accepted. The fine is cancelled.";
    } else {
        lastMessage = "Appeal " + appealId + " was rejected. The fine is unpaid again.";
    }
    notify(appeal->getOwnerId(), lastMessage);
    return true;
}

// ---------------- Lookups ----------------

const Violation* SecurityOfficer::getViolation(const std::string& violationId) const {
    for (size_t i = 0; i < violations.size(); i++) {
        if (violations[i].getId() == violationId) {
            return &violations[i];
        }
    }
    return nullptr;
}

const Fine* SecurityOfficer::getFine(const std::string& fineId) const {
    for (size_t i = 0; i < fines.size(); i++) {
        if (fines[i].getId() == fineId) {
            return &fines[i];
        }
    }
    return nullptr;
}

const Fine* SecurityOfficer::getFineForViolation(const std::string& violationId) const {
    for (size_t i = 0; i < fines.size(); i++) {
        if (fines[i].getViolationId() == violationId) {
            return &fines[i];
        }
    }
    return nullptr;
}

const Appeal* SecurityOfficer::getAppeal(const std::string& appealId) const {
    for (size_t i = 0; i < appeals.size(); i++) {
        if (appeals[i].getId() == appealId) {
            return &appeals[i];
        }
    }
    return nullptr;
}

Fine* SecurityOfficer::findFine(const std::string& fineId) {
    for (size_t i = 0; i < fines.size(); i++) {
        if (fines[i].getId() == fineId) {
            return &fines[i];
        }
    }
    return nullptr;
}

Appeal* SecurityOfficer::findAppeal(const std::string& appealId) {
    for (size_t i = 0; i < appeals.size(); i++) {
        if (appeals[i].getId() == appealId) {
            return &appeals[i];
        }
    }
    return nullptr;
}

std::vector<std::string> SecurityOfficer::getNotificationsFor(const std::string& ownerId) const {
    std::vector<std::string> result;
    for (size_t i = 0; i < notifications.size(); i++) {
        if (notifications[i].ownerId == ownerId) {
            result.push_back(notifications[i].message);
        }
    }
    return result;
}

int SecurityOfficer::getViolationCount() const {
    return static_cast<int>(violations.size());
}

// ---------------- Data management (CSV files) ----------------

void SecurityOfficer::writeRecord(std::ofstream& file, const EnforcementRecord& record) {
    // toCsv() is virtual, so each record type writes its own fields.
    file << record.toCsv() << "\n";
}

bool SecurityOfficer::saveToFiles(const std::string& folder) const {
    std::ofstream violationFile(folder + "/violations.csv");
    std::ofstream fineFile(folder + "/fines.csv");
    std::ofstream appealFile(folder + "/appeals.csv");
    if (!violationFile || !fineFile || !appealFile) {
        return false;
    }

    violationFile << Violation::csvHeader() << "\n";
    for (size_t i = 0; i < violations.size(); i++) {
        writeRecord(violationFile, violations[i]);
    }

    fineFile << Fine::csvHeader() << "\n";
    for (size_t i = 0; i < fines.size(); i++) {
        writeRecord(fineFile, fines[i]);
    }

    appealFile << Appeal::csvHeader() << "\n";
    for (size_t i = 0; i < appeals.size(); i++) {
        writeRecord(appealFile, appeals[i]);
    }
    return true;
}

bool SecurityOfficer::loadFromFiles(const std::string& folder) {
    std::ifstream violationFile(folder + "/violations.csv");
    std::ifstream fineFile(folder + "/fines.csv");
    std::ifstream appealFile(folder + "/appeals.csv");
    if (!violationFile || !fineFile || !appealFile) {
        lastMessage = "No saved enforcement data was found in " + folder + ".";
        return false;
    }

    violations.clear();
    fines.clear();
    appeals.clear();
    receiptCount = 0;
    std::string line;

    std::getline(violationFile, line);     // skip the header line
    while (std::getline(violationFile, line)) {
        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() == 9) {
            violations.push_back(Violation(fields[0], fields[1], fields[2], fields[3], fields[4],
                                           fields[5], fields[6], fields[7], fields[8]));
        }
    }

    std::getline(fineFile, line);
    while (std::getline(fineFile, line)) {
        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() == 10) {
            fines.push_back(Fine(fields[0], fields[1], fields[2], std::atof(fields[3].c_str()),
                                 fields[4], fields[5], fields[6], fields[7],
                                 std::atof(fields[8].c_str()), fields[9]));
            if (!fields[9].empty()) {
                receiptCount++;
            }
        }
    }

    std::getline(appealFile, line);
    while (std::getline(appealFile, line)) {
        std::vector<std::string> fields = splitCsv(line);
        if (fields.size() == 6) {
            appeals.push_back(Appeal(fields[0], fields[1], fields[2], fields[3], fields[4],
                                     fields[5]));
        }
    }

    lastMessage = "Loaded " + std::to_string(violations.size()) + " violation(s), "
                  + std::to_string(fines.size()) + " fine(s) and "
                  + std::to_string(appeals.size()) + " appeal(s).";
    return true;
}

// ---------------- Helpers ----------------

std::string SecurityOfficer::makeId(const std::string& prefix, int number) {
    std::string digits = std::to_string(number);
    while (digits.size() < 4) {
        digits = "0" + digits;
    }
    return prefix + "-" + digits;
}

// Same rule as the team's Payment class: 16 digits, and a card number
// ending in 0000 is declined (used to test a failed payment).
bool SecurityOfficer::isCardAccepted(const std::string& cardNumber) {
    std::string digits;
    for (size_t i = 0; i < cardNumber.size(); i++) {
        char c = cardNumber[i];
        if (c >= '0' && c <= '9') {
            digits += c;
        } else if (c != ' ' && c != '-') {
            return false;
        }
    }
    return digits.size() == 16 && digits.substr(12) != "0000";
}

bool SecurityOfficer::isValidDate(const std::string& date) {
    if (date.size() < 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) {
            return false;
        }
    }
    return true;
}

std::string SecurityOfficer::addDays(const std::string& date, int days) {
    std::tm t = {};
    t.tm_year = std::atoi(date.substr(0, 4).c_str()) - 1900;
    t.tm_mon = std::atoi(date.substr(5, 2).c_str()) - 1;
    t.tm_mday = std::atoi(date.substr(8, 2).c_str()) + days;
    t.tm_hour = 12;
    t.tm_isdst = -1;
    std::mktime(&t);    // fixes the day, month and year after adding the days
    char buffer[11];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &t);
    return buffer;
}

std::string SecurityOfficer::currentDateTime() {
    std::time_t now = std::time(nullptr);
    char buffer[17];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", std::localtime(&now));
    return buffer;
}

std::vector<std::string> SecurityOfficer::splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == ',') {
            fields.push_back(current);
            current = "";
        } else if (line[i] != '\r') {
            current += line[i];
        }
    }
    fields.push_back(current);
    return fields;
}
