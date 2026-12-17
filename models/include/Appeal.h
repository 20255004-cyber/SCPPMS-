#ifndef APPEAL_H
#define APPEAL_H

#include "EnforcementRecord.h"
#include <string>

// An appeal against a fine (UC-11). The Parking Administrator reviews it.
class Appeal : public EnforcementRecord {
private:
    std::string fineId;
    std::string ownerId;
    std::string reason;
    std::string submittedAt;

public:
    static const std::string UNDER_REVIEW;
    static const std::string ACCEPTED;
    static const std::string REJECTED;

    Appeal(const std::string& id, const std::string& fineId, const std::string& ownerId,
           const std::string& reason, const std::string& submittedAt,
           const std::string& status = UNDER_REVIEW);

    std::string getFineId() const;
    std::string getOwnerId() const;
    std::string getReason() const;
    std::string getSubmittedAt() const;

    // From the class diagram
    void submit();                 // status becomes UNDER_REVIEW
    bool review(bool accepted);    // UNDER_REVIEW -> ACCEPTED or REJECTED

    void display() const override;
    std::string toCsv() const override;
    static std::string csvHeader();
};

#endif // APPEAL_H
