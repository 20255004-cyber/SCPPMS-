#include "../include/Fine.h"
#include <iostream>
#include <sstream>
#include <iomanip>

const std::string Fine::RECORDED = "RECORDED";
const std::string Fine::UNPAID = "UNPAID";
const std::string Fine::OVERDUE = "OVERDUE";
const std::string Fine::PAID = "PAID";
const std::string Fine::UNDER_REVIEW = "UNDER_REVIEW";
const std::string Fine::CANCELLED = "CANCELLED";
const double Fine::LATE_FEE = 50.0;

Fine::Fine(const std::string& id, const std::string& violationId, const std::string& ownerId,
           double amount, const std::string& issueDate, const std::string& dueDate,
           const std::string& status, const std::string& paidDate,
           double paidAmount, const std::string& receiptNumber)
    : EnforcementRecord(id, status),
      violationId(violationId), ownerId(ownerId), amount(amount),
      issueDate(issueDate), dueDate(dueDate), paidDate(paidDate),
      paidAmount(paidAmount), receiptNumber(receiptNumber) {}

std::string Fine::getViolationId() const { return violationId; }
std::string Fine::getOwnerId() const { return ownerId; }
double Fine::getAmount() const { return amount; }
std::string Fine::getIssueDate() const { return issueDate; }
std::string Fine::getDueDate() const { return dueDate; }
std::string Fine::getPaidDate() const { return paidDate; }
double Fine::getPaidAmount() const { return paidAmount; }
std::string Fine::getReceiptNumber() const { return receiptNumber; }

double Fine::getAmountDue() const {
    if (getStatus() == OVERDUE) {
        return amount + LATE_FEE;
    }
    return amount;
}

bool Fine::canBePaid() const {
    return getStatus() == UNPAID || getStatus() == OVERDUE;
}

bool Fine::canBeAppealed() const {
    return getStatus() == UNPAID;
}

bool Fine::markOwnerNotified() {
    if (getStatus() != RECORDED) {
        return false;
    }
    setStatus(UNPAID);
    return true;
}

bool Fine::checkOverdue(const std::string& today) {
    // Dates are written as YYYY-MM-DD, so comparing them as text gives the right order.
    if (getStatus() == UNPAID && today.substr(0, 10) > dueDate) {
        setStatus(OVERDUE);
        return true;
    }
    return false;
}

bool Fine::pay(const std::string& receipt, const std::string& date) {
    if (!canBePaid()) {
        return false;
    }
    paidAmount = getAmountDue();
    paidDate = date;
    receiptNumber = receipt;
    setStatus(PAID);
    return true;
}

bool Fine::applyAppealDecision(bool accepted) {
    if (getStatus() != UNDER_REVIEW) {
        return false;
    }
    setStatus(accepted ? CANCELLED : UNPAID);
    return true;
}

Appeal Fine::submitAppeal(const std::string& appealId, const std::string& reason,
                          const std::string& date) {
    if (!canBeAppealed()) {
        return Appeal("", getId(), ownerId, reason, date, "");
    }
    Appeal appeal(appealId, getId(), ownerId, reason, date);
    appeal.submit();
    setStatus(UNDER_REVIEW);
    return appeal;
}

std::string Fine::getReceipt() const {
    if (getStatus() != PAID) {
        return "";
    }
    return "Receipt " + receiptNumber + " | Fine " + getId() + " | Violation " + violationId
           + " | Paid " + moneyText(paidAmount) + " EGP on " + paidDate;
}

double Fine::amountForType(const std::string& violationType) {
    if (violationType == "No Permit") return 300.0;
    if (violationType == "Expired Permit") return 200.0;
    if (violationType == "Wrong Zone") return 150.0;
    if (violationType == "Blocking Fire Hydrant") return 500.0;
    return 100.0;
}

std::string Fine::moneyText(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

void Fine::display() const {
    std::cout << "Fine " << getId()
              << " | Violation: " << violationId
              << " | Amount: " << moneyText(getAmountDue()) << " EGP"
              << " | Due: " << dueDate
              << " | Status: " << getStatus();
    if (getStatus() == PAID) {
        std::cout << " | Receipt: " << receiptNumber;
    }
    std::cout << "\n";
}

std::string Fine::toCsv() const {
    return getId() + "," + clean(violationId) + "," + clean(ownerId) + "," + moneyText(amount) + ","
           + clean(issueDate) + "," + clean(dueDate) + "," + getStatus() + ","
           + clean(paidDate) + "," + moneyText(paidAmount) + "," + clean(receiptNumber);
}

std::string Fine::csvHeader() {
    return "fine_id,violation_id,owner_id,amount,issue_date,due_date,status,paid_date,paid_amount,receipt_number";
}
