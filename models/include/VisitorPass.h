/**
 * file VisitorPass.h
 * brief Declares the VisitorPass model: a one-day parking pass for a visitor.
 *        Fields match the `visitor_passes` table in database/schema.sql.
 *        The gate (DatabaseManager::isPlateAuthorized) reads rows with
 *        approval_status = 'APPROVED' and valid_date = today.
 */

#ifndef VISITOR_PASS_H
#define VISITOR_PASS_H

#include <string>

class VisitorPass {
private:
    std::string passId;          // PASS00001
    std::string visitorId;       // VIS00001
    std::string plateNumber;
    std::string zoneId;          // normally "ZONE_C" (visitors parking)
    std::string validDate;       // YYYY-MM-DD  (one day only)
    std::string approvalStatus;  // PENDING / APPROVED / REJECTED / USED
    std::string qrCodePath;      // generated/qr_codes/<passId>.*

public:
    VisitorPass() = default;
    VisitorPass(const std::string& passId, const std::string& visitorId,
                const std::string& plateNumber, const std::string& zoneId,
                const std::string& validDate,
                const std::string& approvalStatus = "PENDING",
                const std::string& qrCodePath = "");

    std::string getPassId() const;
    std::string getVisitorId() const;
    std::string getPlateNumber() const;
    std::string getZoneId() const;
    std::string getValidDate() const;
    std::string getApprovalStatus() const;
    std::string getQrCodePath() const;

    // State changes. Return false when the change is not allowed.
    bool approve(const std::string& qrPath);   // PENDING -> APPROVED
    bool reject();                             // PENDING -> REJECTED
    bool markUsed();                           // APPROVED -> USED

    // true only if APPROVED and currentDate is the visit day
    bool isValidOn(const std::string& currentDate) const;

    static std::string formatId(int number);               // "PASS00001"
    static bool isValidDateFormat(const std::string& d);   // YYYY-MM-DD
};

#endif // VISITOR_PASS_H
