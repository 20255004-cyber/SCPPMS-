#ifndef PAYMENT_GATEWAY_H
#define PAYMENT_GATEWAY_H

#include "ParkingAuthorization.h"
#include "Payment.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// PaymentGateway (Controller)
//
// Implements the permit workflow of FR3:
//   1. submitPermitRequest / submitVisitorPassRequest   -> PENDING_PAYMENT
//   2. simulatePayment                                  -> PENDING_APPROVAL
//   3. approveAndActivate (administrator)               -> ACTIVE + QR files in generated_qr/
//      rejectRequest      (administrator)               -> REJECTED + payment refunded
//
// Error handling:
//   std::invalid_argument - bad input (unknown id, bad plate, bad date ...)
//   std::logic_error      - action not allowed in the current state
//   A declined payment is NOT an exception: simulatePayment() returns false.
// ---------------------------------------------------------------------------
class PaymentGateway {
public:
    explicit PaymentGateway(std::string qrDirectory = "generated_qr",
                            std::string dataDirectory = "data");

    // ---- 1. submit requests -------------------------------------------------
    // Returns the new authorization id (e.g. "PRM-0001").
    std::string submitPermitRequest(const std::string& ownerId, const std::string& plateNumber,
                                    const std::string& permitType, const std::string& zoneId,
                                    const std::string& issueDate = "");
    // Visitor passes are registered by a host (staff member) - FR6.
    std::string submitVisitorPassRequest(const std::string& visitorId, const std::string& hostId,
                                         const std::string& plateNumber, const std::string& visitDate);

    // ---- 2. payment simulation ---------------------------------------------
    // Returns true if the payment succeeded. On success the request moves to
    // PENDING_APPROVAL. On failure the request stays PENDING_PAYMENT (retry allowed).
    bool simulatePayment(const std::string& authorizationId, PaymentMethod method,
                         const std::string& accountNumber);

    // ---- 3. administrator decisions ----------------------------------------
    // Activates a paid request, generates the QR code and writes the files
    // into generated_qr/. Returns the path of the generated SVG.
    std::string approveAndActivate(const std::string& adminId, const std::string& authorizationId);
    void rejectRequest(const std::string& adminId, const std::string& authorizationId,
                       const std::string& reason);
    void revoke(const std::string& adminId, const std::string& authorizationId);

    // ---- renewal -------------------------------------------------------------
    void requestRenewal(const std::string& authorizationId, const std::string& currentDate = "");

    // ---- queries -------------------------------------------------------------
    std::shared_ptr<ParkingAuthorization> getAuthorization(const std::string& authorizationId) const;
    std::vector<Payment> getPayments(const std::string& authorizationId) const;
    std::vector<std::shared_ptr<ParkingAuthorization>> findByStatus(AuthStatus status) const;
    std::vector<std::shared_ptr<ParkingAuthorization>> findByOwner(const std::string& ownerId) const;
    // Active + valid authorization for a plate (used by the gate / security officer).
    std::shared_ptr<ParkingAuthorization> findValidByPlate(const std::string& plateNumber,
                                                           const std::string& currentDate = "") const;
    // Checks a scanned QR payload (checksum + status + validity window).
    bool verifyQrPayload(const std::string& payload, const std::string& currentDate = "") const;
    std::string getRejectionReason(const std::string& authorizationId) const;

    // ---- persistence (data/authorizations.txt, data/payments.txt) -------------
    void save() const;
    void load();

    const std::string& getQrDirectory() const { return qrDirectory_; }

private:
    static std::string makeId(const std::string& prefix, int n);
    std::string nextId(const std::string& prefix);
    std::shared_ptr<ParkingAuthorization> require(const std::string& authorizationId) const;
    bool hasOpenRequestForPlate(const std::string& plate) const;
    std::string generateQrFiles(ParkingAuthorization& auth);   // returns SVG path
    Payment* findSuccessfulPayment(const std::string& authorizationId);

    std::string qrDirectory_;
    std::string dataDirectory_;
    std::map<std::string, std::shared_ptr<ParkingAuthorization>> authorizations_;
    std::vector<Payment> payments_;
    std::map<std::string, std::string> rejectionReasons_;
    std::map<std::string, int> counters_;     // per prefix: PRM / VIS / PAY
};

#endif
