#ifndef PERMIT_H
#define PERMIT_H

#include "ParkingAuthorization.h"

#include <memory>
#include <string>

// ---------------------------------------------------------------------------
// Permit: semester / annual permit for students, faculty and staff
// ---------------------------------------------------------------------------
class Permit : public ParkingAuthorization {
public:
    static const char* STUDENT_SEMESTER;   // 120 days, 500 EGP
    static const char* STAFF_ANNUAL;       // 365 days, 1200 EGP

    // Throws std::invalid_argument for unknown permit types.
    Permit(std::string authorizationId, std::string ownerId, std::string plateNumber,
           std::string permitType, std::string zoneId, std::string issueDate);

    static bool isKnownType(const std::string& permitType);
    static int  validityDays(const std::string& permitType);
    static double feeFor(const std::string& permitType);

    const std::string& getPermitType() const    { return permitType_; }
    const std::string& getZoneId() const        { return zoneId_; }
    const std::string& getPaymentStatus() const { return paymentStatus_; }
    void setPaymentStatus(const std::string& s) { paymentStatus_ = s; }

    bool renew(const std::string& currentDate);   // starts a renewal (needs a new payment)

    std::string getType() const override { return "PERMIT"; }
    double      getFee() const override  { return feeFor(permitType_); }
    std::string serialize() const override;

    static std::shared_ptr<Permit> fromFields(const std::string& line);

private:
    std::string permitType_;
    std::string zoneId_;
    std::string paymentStatus_;   // UNPAID / PAID / REFUNDED
};

#endif
