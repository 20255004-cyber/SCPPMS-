#ifndef FINE_H
#define FINE_H

#include "EnforcementRecord.h"
#include "Appeal.h"
#include <string>

// A fine generated from a violation (FR8). Its status follows
// State Diagram 2 (Violation Fine) from Phase 2:
//   RECORDED -> UNPAID -> PAID
//   UNPAID -> OVERDUE -> PAID (amount + late fee)
//   UNPAID -> UNDER_REVIEW -> CANCELLED (appeal accepted) or UNPAID (appeal rejected)
class Fine : public EnforcementRecord {
private:
    std::string violationId;
    std::string ownerId;
    double amount;
    std::string issueDate;      // "YYYY-MM-DD"
    std::string dueDate;        // "YYYY-MM-DD"
    std::string paidDate;
    double paidAmount;
    std::string receiptNumber;

public:
    static const std::string RECORDED;
    static const std::string UNPAID;
    static const std::string OVERDUE;
    static const std::string PAID;
    static const std::string UNDER_REVIEW;
    static const std::string CANCELLED;
    static const int DAYS_TO_PAY = 14;
    static const double LATE_FEE;

    Fine(const std::string& id, const std::string& violationId, const std::string& ownerId,
         double amount, const std::string& issueDate, const std::string& dueDate,
         const std::string& status = RECORDED, const std::string& paidDate = "",
         double paidAmount = 0.0, const std::string& receiptNumber = "");

    std::string getViolationId() const;
    std::string getOwnerId() const;
    double getAmount() const;
    double getAmountDue() const;          // amount + late fee when overdue
    std::string getIssueDate() const;
    std::string getDueDate() const;
    std::string getPaidDate() const;
    double getPaidAmount() const;
    std::string getReceiptNumber() const;

    bool canBePaid() const;               // UNPAID or OVERDUE
    bool canBeAppealed() const;           // UNPAID only

    // State changes. Each one checks that the change is allowed.
    bool markOwnerNotified();                                         // RECORDED -> UNPAID
    bool checkOverdue(const std::string& today);                      // UNPAID -> OVERDUE
    bool pay(const std::string& receipt, const std::string& date);    // -> PAID
    bool applyAppealDecision(bool accepted);                          // -> CANCELLED / UNPAID

    // From the class diagram. Returns an appeal with an empty id if the fine
    // cannot be appealed.
    Appeal submitAppeal(const std::string& appealId, const std::string& reason,
                        const std::string& date);

    std::string getReceipt() const;       // "" if the fine is not paid

    static double amountForType(const std::string& violationType);
    static std::string moneyText(double value);

    void display() const override;
    std::string toCsv() const override;
    static std::string csvHeader();
};

#endif // FINE_H
