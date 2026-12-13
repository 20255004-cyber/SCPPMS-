#include "VisitorPass.h"
#include <cctype>
#include <initializer_list>

VisitorPass::VisitorPass(const std::string& passId, const std::string& visitorId,
                         const std::string& plateNumber, const std::string& zoneId,
                         const std::string& validDate,
                         const std::string& approvalStatus,
                         const std::string& qrCodePath)
    : passId(passId), visitorId(visitorId), plateNumber(plateNumber),
      zoneId(zoneId), validDate(validDate), approvalStatus(approvalStatus),
      qrCodePath(qrCodePath) {}

std::string VisitorPass::getPassId() const { return passId; }
std::string VisitorPass::getVisitorId() const { return visitorId; }
std::string VisitorPass::getPlateNumber() const { return plateNumber; }
std::string VisitorPass::getZoneId() const { return zoneId; }
std::string VisitorPass::getValidDate() const { return validDate; }
std::string VisitorPass::getApprovalStatus() const { return approvalStatus; }
std::string VisitorPass::getQrCodePath() const { return qrCodePath; }

bool VisitorPass::approve(const std::string& qrPath) {
    if (approvalStatus != "PENDING") return false;
    qrCodePath = qrPath;
    approvalStatus = "APPROVED";
    return true;
}

bool VisitorPass::reject() {
    if (approvalStatus != "PENDING") return false;
    approvalStatus = "REJECTED";
    return true;
}

bool VisitorPass::markUsed() {
    if (approvalStatus != "APPROVED") return false;
    approvalStatus = "USED";
    return true;
}

bool VisitorPass::isValidOn(const std::string& currentDate) const {
    return approvalStatus == "APPROVED" && currentDate == validDate;
}

std::string VisitorPass::formatId(int number) {
    std::string digits = std::to_string(number);
    while (digits.size() < 5) digits = "0" + digits;
    return "PASS" + digits;
}

bool VisitorPass::isValidDateFormat(const std::string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-')
        return false;

    for (int i : {0, 1, 2, 3, 5, 6, 8, 9}) {
        if (!std::isdigit(static_cast<unsigned char>(d[i])))
            return false;
    }

    int year = std::stoi(d.substr(0, 4));
    int month = std::stoi(d.substr(5, 2));
    int day = std::stoi(d.substr(8, 2));

    if (month < 1 || month > 12 || day < 1)
        return false;

    int days[] = {31, 28, 31, 30, 31, 30,
                  31, 31, 30, 31, 30, 31};

    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (leapYear)
        days[1] = 29;

    return day <= days[month - 1];
}
