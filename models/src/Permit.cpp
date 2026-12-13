#include "Permit.h"

#include "Permit.h"

#include "DateUtils.h"
#include "StringUtils.h"

#include <stdexcept>
#include <vector>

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
