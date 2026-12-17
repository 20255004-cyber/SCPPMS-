#include "../include/Appeal.h"
#include <iostream>

const std::string Appeal::UNDER_REVIEW = "UNDER_REVIEW";
const std::string Appeal::ACCEPTED = "ACCEPTED";
const std::string Appeal::REJECTED = "REJECTED";

Appeal::Appeal(const std::string& id, const std::string& fineId, const std::string& ownerId,
               const std::string& reason, const std::string& submittedAt,
               const std::string& status)
    : EnforcementRecord(id, status),
      fineId(fineId), ownerId(ownerId), reason(reason), submittedAt(submittedAt) {}

std::string Appeal::getFineId() const { return fineId; }
std::string Appeal::getOwnerId() const { return ownerId; }
std::string Appeal::getReason() const { return reason; }
std::string Appeal::getSubmittedAt() const { return submittedAt; }

void Appeal::submit() {
    setStatus(UNDER_REVIEW);
}

bool Appeal::review(bool accepted) {
    if (getStatus() != UNDER_REVIEW) {
        return false;
    }
    setStatus(accepted ? ACCEPTED : REJECTED);
    return true;
}

void Appeal::display() const {
    std::cout << "Appeal " << getId()
              << " | Fine: " << fineId
              << " | Reason: " << reason
              << " | Sent: " << submittedAt
              << " | Status: " << getStatus() << "\n";
}

std::string Appeal::toCsv() const {
    return getId() + "," + clean(fineId) + "," + clean(ownerId) + "," + clean(reason) + ","
           + clean(submittedAt) + "," + getStatus();
}

std::string Appeal::csvHeader() {
    return "appeal_id,fine_id,owner_id,reason,submitted_at,status";
}
