#include "ParkingAuthorization.h"
#include "Permit.h"
#include "DateUtils.h"
#include "StringUtils.h"

#include <cstdio>
#include <stdexcept>
#include <vector>

// ===========================================================================
// AuthStatus helpers
// ===========================================================================
std::string toString(AuthStatus s) {
    switch (s) {
        case AuthStatus::PENDING_PAYMENT:  return "PENDING_PAYMENT";
        case AuthStatus::PENDING_APPROVAL: return "PENDING_APPROVAL";
        case AuthStatus::ACTIVE:           return "ACTIVE";
        case AuthStatus::REJECTED:         return "REJECTED";
        case AuthStatus::EXPIRED:          return "EXPIRED";
        case AuthStatus::REVOKED:          return "REVOKED";
    }
    return "UNKNOWN";
}

AuthStatus authStatusFromString(const std::string& t) {
    if (t == "PENDING_PAYMENT")  return AuthStatus::PENDING_PAYMENT;
    if (t == "PENDING_APPROVAL") return AuthStatus::PENDING_APPROVAL;
    if (t == "ACTIVE")           return AuthStatus::ACTIVE;
    if (t == "REJECTED")         return AuthStatus::REJECTED;
    if (t == "EXPIRED")          return AuthStatus::EXPIRED;
    if (t == "REVOKED")          return AuthStatus::REVOKED;
    throw std::invalid_argument("Unknown authorization status: " + t);
}

// ===========================================================================
// ParkingAuthorization
// ===========================================================================
ParkingAuthorization::ParkingAuthorization(std::string authorizationId, std::string ownerId,
                                           std::string plateNumber, std::string issueDate,
                                           std::string expiryDate)
    : authorizationId_(std::move(authorizationId)),
      ownerId_(strutil::sanitize(ownerId)),
      plateNumber_(strutil::toUpper(strutil::trim(plateNumber))),
      issueDate_(std::move(issueDate)),
      expiryDate_(std::move(expiryDate)),
      status_(AuthStatus::PENDING_PAYMENT) {
    if (authorizationId_.empty()) throw std::invalid_argument("Authorization id is required");
    if (ownerId_.empty())         throw std::invalid_argument("Owner id is required");
    if (plateNumber_.empty())     throw std::invalid_argument("Plate number is required");
    if (plateNumber_.find('|') != std::string::npos || plateNumber_.find('\n') != std::string::npos)
        throw std::invalid_argument("Plate number must not contain ';' or '|'");
    if (plateNumber_.find(';') != std::string::npos)
        throw std::invalid_argument("Plate number must not contain ';' or '|'");
    if (!dateutil::isValidDate(issueDate_) || !dateutil::isValidDate(expiryDate_))
        throw std::invalid_argument("Dates must use the format YYYY-MM-DD");
    if (expiryDate_ < issueDate_) throw std::invalid_argument("Expiry date is before issue date");
}

void ParkingAuthorization::markPaid() {
    if (status_ != AuthStatus::PENDING_PAYMENT)
        throw std::logic_error("Cannot mark as paid from state " + toString(status_));
    status_ = AuthStatus::PENDING_APPROVAL;
}

void ParkingAuthorization::activate() {
    if (status_ != AuthStatus::PENDING_APPROVAL)
        throw std::logic_error("Only a paid, pending request can be activated (state is " +
                               toString(status_) + ")");
    status_ = AuthStatus::ACTIVE;
}

void ParkingAuthorization::reject() {
    if (status_ != AuthStatus::PENDING_APPROVAL && status_ != AuthStatus::PENDING_PAYMENT)
        throw std::logic_error("Cannot reject from state " + toString(status_));
    status_ = AuthStatus::REJECTED;
}

void ParkingAuthorization::revoke() {
    if (status_ == AuthStatus::REJECTED || status_ == AuthStatus::REVOKED)
        throw std::logic_error("Already " + toString(status_));
    status_ = AuthStatus::REVOKED;
}

void ParkingAuthorization::refreshExpiry(const std::string& currentDate) {
    if (status_ == AuthStatus::ACTIVE && currentDate > expiryDate_) status_ = AuthStatus::EXPIRED;
}

void ParkingAuthorization::setExpiryDate(const std::string& expiryDate) {
    if (!dateutil::isValidDate(expiryDate)) throw std::invalid_argument("Invalid expiry date");
    expiryDate_ = expiryDate;
}

bool ParkingAuthorization::isValid(const std::string& currentDate) const {
    return status_ == AuthStatus::ACTIVE && currentDate >= issueDate_ && currentDate <= expiryDate_;
}

// QR payload: SCPPMS;<id>;<plate>;<expiry>;<checksum>   (";" because "|" is the file delimiter)
// The checksum (FNV-1a) lets the gate detect payloads that were edited by hand.
std::string ParkingAuthorization::generateQrCode() {
    std::string body = "SCPPMS;" + authorizationId_ + ";" + plateNumber_ + ";" + expiryDate_;
    unsigned int hash = 2166136261u;
    for (unsigned char c : body) { hash ^= c; hash *= 16777619u; }
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%08X", hash);
    qrCode_ = body + ";" + buf;
    return qrCode_;
}

std::string ParkingAuthorization::serializeBase() const {
    return authorizationId_ + "|" + ownerId_ + "|" + plateNumber_ + "|" + issueDate_ + "|" +
           expiryDate_ + "|" + toString(status_) + "|" + qrCode_;
}

void ParkingAuthorization::restoreState(AuthStatus status, const std::string& qr) {
    status_ = status;
    qrCode_ = qr;
}

std::shared_ptr<ParkingAuthorization> ParkingAuthorization::deserialize(const std::string& line) {
    std::vector<std::string> f = strutil::split(line);
    if (f.empty()) throw std::invalid_argument("Empty authorization record");
    if (f[0] == "PERMIT")       return Permit::fromFields(line);
    if (f[0] == "VISITOR_PASS") return VisitorPass::fromFields(line);
    throw std::invalid_argument("Unknown authorization type: " + f[0]);
}

// ===========================================================================
// Permit
// ===========================================================================
const char* Permit::STUDENT_SEMESTER = "STUDENT_SEMESTER";
const char* Permit::STAFF_ANNUAL     = "STAFF_ANNUAL";

bool Permit::isKnownType(const std::string& t) { return t == STUDENT_SEMESTER || t == STAFF_ANNUAL; }

int Permit::validityDays(const std::string& t) {
    if (t == STUDENT_SEMESTER) return 120;
    if (t == STAFF_ANNUAL)     return 365;
    throw std::invalid_argument("Unknown permit type: " + t);
}

double Permit::feeFor(const std::string& t) {
    if (t == STUDENT_SEMESTER) return 500.0;
    if (t == STAFF_ANNUAL)     return 1200.0;
    throw std::invalid_argument("Unknown permit type: " + t);
}

Permit::Permit(std::string id, std::string ownerId, std::string plate, std::string permitType,
               std::string zoneId, std::string issueDate)
    : ParkingAuthorization(std::move(id), std::move(ownerId), std::move(plate), issueDate,
                           dateutil::isValidDate(issueDate) && isKnownType(permitType)
                               ? dateutil::addDays(issueDate, validityDays(permitType))
                               : issueDate),
      permitType_(permitType),
      zoneId_(strutil::sanitize(zoneId)),
      paymentStatus_("UNPAID") {
    if (!isKnownType(permitType_)) throw std::invalid_argument("Unknown permit type: " + permitType_);
    if (zoneId_.empty()) throw std::invalid_argument("Zone id is required");
}

// Renewal: allowed for ACTIVE or EXPIRED permits. The permit goes back to
// PENDING_PAYMENT and must be paid and approved again.
bool Permit::renew(const std::string& currentDate) {
    AuthStatus s = getStatus();
    if (s != AuthStatus::ACTIVE && s != AuthStatus::EXPIRED) return false;
    std::string base = getExpiryDate() > currentDate ? getExpiryDate() : currentDate;
    setExpiryDate(dateutil::addDays(base, validityDays(permitType_)));
    restoreState(AuthStatus::PENDING_PAYMENT, "");
    paymentStatus_ = "UNPAID";
    return true;
}

std::string Permit::serialize() const {
    return "PERMIT|" + serializeBase() + "|" + permitType_ + "|" + zoneId_ + "|" + paymentStatus_;
}

std::shared_ptr<Permit> Permit::fromFields(const std::string& line) {
    std::vector<std::string> f = strutil::split(line);
    // PERMIT|id|owner|plate|issue|expiry|status|qr|type|zone|paymentStatus
    if (f.size() < 11) throw std::invalid_argument("Corrupted permit record: " + line);
    auto p = std::make_shared<Permit>(f[1], f[2], f[3], f[8], f[9], f[4]);
    p->setExpiryDate(f[5]);
    p->restoreState(authStatusFromString(f[6]), f[7]);
    p->setPaymentStatus(f[10]);
    return p;
}

// ===========================================================================
// VisitorPass
// ===========================================================================
const double VisitorPass::FEE = 50.0;

VisitorPass::VisitorPass(std::string id, std::string visitorId, std::string hostId,
                         std::string plate, std::string validDate, std::string issueDate)
    : ParkingAuthorization(std::move(id), visitorId, std::move(plate), std::move(issueDate), validDate),
      visitorId_(strutil::sanitize(visitorId)),
      hostId_(strutil::sanitize(hostId)),
      validDate_(std::move(validDate)) {
    if (hostId_.empty()) throw std::invalid_argument("A visitor pass needs a host");
}

bool VisitorPass::isValid(const std::string& currentDate) const {
    return getStatus() == AuthStatus::ACTIVE && currentDate == validDate_;
}

std::string VisitorPass::serialize() const {
    return "VISITOR_PASS|" + serializeBase() + "|" + visitorId_ + "|" + hostId_ + "|" + validDate_;
}

std::shared_ptr<VisitorPass> VisitorPass::fromFields(const std::string& line) {
    std::vector<std::string> f = strutil::split(line);
    // VISITOR_PASS|id|owner|plate|issue|expiry|status|qr|visitor|host|validDate
    if (f.size() < 11) throw std::invalid_argument("Corrupted visitor pass record: " + line);
    auto v = std::make_shared<VisitorPass>(f[1], f[8], f[9], f[3], f[10], f[4]);
    v->restoreState(authStatusFromString(f[6]), f[7]);
    return v;
}
