#ifndef PARKING_AUTHORIZATION_H
#define PARKING_AUTHORIZATION_H

#include <memory>
#include <string>

// Lifecycle of a permit / visitor pass (matches the State Transition Diagram):
//   PENDING_PAYMENT -> PENDING_APPROVAL -> ACTIVE -> EXPIRED / REVOKED
//   PENDING_APPROVAL -> REJECTED
enum class AuthStatus {
    PENDING_PAYMENT,   // request submitted, fee not paid yet
    PENDING_APPROVAL,  // fee paid, waiting for the Parking Administrator
    ACTIVE,            // approved: QR code generated, gate may open
    REJECTED,          // administrator rejected the request
    EXPIRED,           // expiry date passed
    REVOKED            // cancelled by the administrator
};

std::string toString(AuthStatus status);
AuthStatus  authStatusFromString(const std::string& text);   // throws std::invalid_argument

// ---------------------------------------------------------------------------
// <<abstract>> ParkingAuthorization
// ---------------------------------------------------------------------------
class ParkingAuthorization {
protected:
    ParkingAuthorization(std::string authorizationId, std::string ownerId,
                         std::string plateNumber, std::string issueDate,
                         std::string expiryDate);

public:
    virtual ~ParkingAuthorization() = default;

    // ---- getters
    const std::string& getAuthorizationId() const { return authorizationId_; }
    const std::string& getOwnerId() const         { return ownerId_; }
    const std::string& getPlateNumber() const     { return plateNumber_; }
    const std::string& getIssueDate() const       { return issueDate_; }
    const std::string& getExpiryDate() const      { return expiryDate_; }
    AuthStatus         getStatus() const          { return status_; }
    const std::string& getQrCode() const          { return qrCode_; }

    // ---- state changes (controllers decide *when*, the model guards *what is legal*)
    void markPaid();                       // PENDING_PAYMENT  -> PENDING_APPROVAL
    void activate();                       // PENDING_APPROVAL -> ACTIVE
    void reject();                         // PENDING_APPROVAL -> REJECTED
    void revoke();                         // ACTIVE/PENDING   -> REVOKED
    void refreshExpiry(const std::string& currentDate);   // ACTIVE -> EXPIRED if date passed
    void setExpiryDate(const std::string& expiryDate);

    // ---- behaviour from the class diagram
    virtual bool isValid(const std::string& currentDate) const;   // ACTIVE and inside validity window
    std::string  generateQrCode();         // builds the QR payload, stores and returns it

    // ---- polymorphic interface (abstraction)
    virtual std::string getType() const = 0;          // "PERMIT" / "VISITOR_PASS"
    virtual double      getFee() const = 0;           // amount to be paid (EGP)
    virtual std::string serialize() const = 0;        // one text line for persistence

    // Rebuilds the correct subclass from a line created by serialize().
    static std::shared_ptr<ParkingAuthorization> deserialize(const std::string& line);

protected:
    std::string serializeBase() const;     // common fields
    void restoreState(AuthStatus status, const std::string& qr);

private:
    std::string authorizationId_;
    std::string ownerId_;
    std::string plateNumber_;
    std::string issueDate_;
    std::string expiryDate_;
    AuthStatus  status_;
    std::string qrCode_;
};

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

// ---------------------------------------------------------------------------
// VisitorPass: one-day pass registered in advance by a host (FR6)
// ---------------------------------------------------------------------------
class VisitorPass : public ParkingAuthorization {
public:
    static const double FEE;      // 50 EGP

    VisitorPass(std::string authorizationId, std::string visitorId, std::string hostId,
                std::string plateNumber, std::string validDate, std::string issueDate);

    const std::string& getVisitorId() const { return visitorId_; }
    const std::string& getHostId() const    { return hostId_; }
    const std::string& getValidDate() const { return validDate_; }

    void deactivate() { revoke(); }

    bool isValid(const std::string& currentDate) const override;   // only valid ON validDate_
    std::string getType() const override { return "VISITOR_PASS"; }
    double      getFee() const override  { return FEE; }
    std::string serialize() const override;

    static std::shared_ptr<VisitorPass> fromFields(const std::string& line);

private:
    std::string visitorId_;
    std::string hostId_;
    std::string validDate_;
};

#endif
