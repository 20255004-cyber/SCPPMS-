#include "PaymentGateway.h"
#include "Permit.h"
#include "DateUtils.h"
#include "QRCodeGenerator.h"
#include "StringUtils.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <sys/stat.h>

namespace {

void makeDirectory(const std::string& path) {
    // Creates the directory if needed (single level, enough for generated_qr/ and data/).
    ::mkdir(path.c_str(), 0755);
}

std::string today(const std::string& given) { return given.empty() ? dateutil::today() : given; }

} // namespace

PaymentGateway::PaymentGateway(std::string qrDirectory, std::string dataDirectory)
    : qrDirectory_(std::move(qrDirectory)), dataDirectory_(std::move(dataDirectory)) {}

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------
std::string PaymentGateway::makeId(const std::string& prefix, int n) {
    std::ostringstream o;
    o << prefix << "-" << std::setw(4) << std::setfill('0') << n;
    return o.str();
}

std::string PaymentGateway::nextId(const std::string& prefix) {
    return makeId(prefix, ++counters_[prefix]);
}

std::shared_ptr<ParkingAuthorization> PaymentGateway::require(const std::string& id) const {
    auto it = authorizations_.find(id);
    if (it == authorizations_.end()) throw std::invalid_argument("Unknown authorization id: " + id);
    return it->second;
}

bool PaymentGateway::hasOpenRequestForPlate(const std::string& plate) const {
    for (const auto& kv : authorizations_) {
        const auto& a = kv.second;
        if (a->getPlateNumber() != plate) continue;
        AuthStatus s = a->getStatus();
        if (s == AuthStatus::PENDING_PAYMENT || s == AuthStatus::PENDING_APPROVAL || s == AuthStatus::ACTIVE)
            return true;
    }
    return false;
}

Payment* PaymentGateway::findSuccessfulPayment(const std::string& authId) {
    for (auto it = payments_.rbegin(); it != payments_.rend(); ++it)
        if (it->getAuthorizationId() == authId && it->getStatus() == PaymentStatus::SUCCESS) return &*it;
    return nullptr;
}

// ---------------------------------------------------------------------------
// 1. submit requests
// ---------------------------------------------------------------------------
std::string PaymentGateway::submitPermitRequest(const std::string& ownerId, const std::string& plateNumber,
                                                const std::string& permitType, const std::string& zoneId,
                                                const std::string& issueDate) {
    std::string plate = strutil::toUpper(strutil::trim(plateNumber));
    if (hasOpenRequestForPlate(plate))
        throw std::logic_error("Plate " + plate + " already has an open or active request");

    std::string id = makeId("PRM", counters_["PRM"] + 1);
    auto permit = std::make_shared<Permit>(id, ownerId, plate, permitType, zoneId, today(issueDate));
    ++counters_["PRM"];                       // only consume the number if construction succeeded
    authorizations_[id] = permit;
    return id;
}

std::string PaymentGateway::submitVisitorPassRequest(const std::string& visitorId, const std::string& hostId,
                                                     const std::string& plateNumber, const std::string& visitDate) {
    std::string plate = strutil::toUpper(strutil::trim(plateNumber));
    if (hasOpenRequestForPlate(plate))
        throw std::logic_error("Plate " + plate + " already has an open or active request");
    if (!dateutil::isValidDate(visitDate)) throw std::invalid_argument("Visit date must be YYYY-MM-DD");
    if (visitDate < dateutil::today()) throw std::invalid_argument("Visit date cannot be in the past");

    std::string id = makeId("VIS", counters_["VIS"] + 1);
    auto pass = std::make_shared<VisitorPass>(id, visitorId, hostId, plate, visitDate, dateutil::today());
    ++counters_["VIS"];
    authorizations_[id] = pass;
    return id;
}

// ---------------------------------------------------------------------------
// 2. payment simulation
// ---------------------------------------------------------------------------
bool PaymentGateway::simulatePayment(const std::string& authId, PaymentMethod method,
                                     const std::string& accountNumber) {
    auto auth = require(authId);
    if (auth->getStatus() != AuthStatus::PENDING_PAYMENT)
        throw std::logic_error("Request " + authId + " is not waiting for payment (state: " +
                               toString(auth->getStatus()) + ")");

    Payment payment(nextId("PAY"), authId, auth->getFee(), method);
    bool ok = payment.process(accountNumber);
    payments_.push_back(payment);

    if (ok) {
        auth->markPaid();
        if (auto permit = std::dynamic_pointer_cast<Permit>(auth)) permit->setPaymentStatus("PAID");
    }
    return ok;
}

// ---------------------------------------------------------------------------
// 3. administrator decisions
// ---------------------------------------------------------------------------
std::string PaymentGateway::approveAndActivate(const std::string& adminId, const std::string& authId) {
    if (strutil::trim(adminId).empty()) throw std::invalid_argument("Administrator id is required");
    auto auth = require(authId);
    if (auth->getStatus() != AuthStatus::PENDING_APPROVAL || !findSuccessfulPayment(authId))
        throw std::logic_error("Request " + authId + " must be paid before approval (state: " +
                               toString(auth->getStatus()) + ")");

    auth->activate();
    auth->generateQrCode();
    return generateQrFiles(*auth);
}

void PaymentGateway::rejectRequest(const std::string& adminId, const std::string& authId,
                                   const std::string& reason) {
    if (strutil::trim(adminId).empty()) throw std::invalid_argument("Administrator id is required");
    if (strutil::trim(reason).empty()) throw std::invalid_argument("A rejection reason is required");
    auto auth = require(authId);
    auth->reject();
    rejectionReasons_[authId] = strutil::sanitize(reason);

    if (Payment* p = findSuccessfulPayment(authId)) {
        p->refund();
        if (auto permit = std::dynamic_pointer_cast<Permit>(auth)) permit->setPaymentStatus("REFUNDED");
    }
}

void PaymentGateway::revoke(const std::string& adminId, const std::string& authId) {
    if (strutil::trim(adminId).empty()) throw std::invalid_argument("Administrator id is required");
    require(authId)->revoke();
}

void PaymentGateway::requestRenewal(const std::string& authId, const std::string& currentDate) {
    auto permit = std::dynamic_pointer_cast<Permit>(require(authId));
    if (!permit) throw std::logic_error("Only permits can be renewed");
    permit->refreshExpiry(today(currentDate));
    if (!permit->renew(today(currentDate)))
        throw std::logic_error("Permit " + authId + " cannot be renewed in state " + toString(permit->getStatus()));
}

// ---------------------------------------------------------------------------
// QR files:  generated_qr/<id>.svg  (scannable image)
//            generated_qr/<id>.txt  (payload + details, useful for the demo / tests)
// ---------------------------------------------------------------------------
std::string PaymentGateway::generateQrFiles(ParkingAuthorization& auth) {
    makeDirectory(qrDirectory_);
    std::string base = qrDirectory_ + "/" + auth.getAuthorizationId();

    if (!QRCodeGenerator::saveSvg(auth.getQrCode(), base + ".svg"))
        throw std::runtime_error("Cannot write QR file: " + base + ".svg");

    std::ofstream txt(base + ".txt");
    if (!txt) throw std::runtime_error("Cannot write QR file: " + base + ".txt");
    txt << "Authorization : " << auth.getAuthorizationId() << " (" << auth.getType() << ")\n"
        << "Owner         : " << auth.getOwnerId() << "\n"
        << "Plate         : " << auth.getPlateNumber() << "\n"
        << "Valid         : " << auth.getIssueDate() << " -> " << auth.getExpiryDate() << "\n"
        << "Status        : " << toString(auth.getStatus()) << "\n"
        << "QR payload    : " << auth.getQrCode() << "\n";
    return base + ".svg";
}

// ---------------------------------------------------------------------------
// queries
// ---------------------------------------------------------------------------
std::shared_ptr<ParkingAuthorization> PaymentGateway::getAuthorization(const std::string& id) const {
    return require(id);
}

std::vector<Payment> PaymentGateway::getPayments(const std::string& authId) const {
    std::vector<Payment> out;
    for (const auto& p : payments_) if (p.getAuthorizationId() == authId) out.push_back(p);
    return out;
}

std::vector<std::shared_ptr<ParkingAuthorization>> PaymentGateway::findByStatus(AuthStatus s) const {
    std::vector<std::shared_ptr<ParkingAuthorization>> out;
    for (const auto& kv : authorizations_) if (kv.second->getStatus() == s) out.push_back(kv.second);
    return out;
}

std::vector<std::shared_ptr<ParkingAuthorization>> PaymentGateway::findByOwner(const std::string& owner) const {
    std::vector<std::shared_ptr<ParkingAuthorization>> out;
    for (const auto& kv : authorizations_) if (kv.second->getOwnerId() == owner) out.push_back(kv.second);
    return out;
}

std::shared_ptr<ParkingAuthorization> PaymentGateway::findValidByPlate(const std::string& plate,
                                                                       const std::string& currentDate) const {
    std::string p = strutil::toUpper(strutil::trim(plate)), d = today(currentDate);
    for (const auto& kv : authorizations_)
        if (kv.second->getPlateNumber() == p && kv.second->isValid(d)) return kv.second;
    return nullptr;
}

bool PaymentGateway::verifyQrPayload(const std::string& payload, const std::string& currentDate) const {
    std::vector<std::string> f = strutil::split(payload, ';');
    if (f.size() != 5 || f[0] != "SCPPMS") return false;
    auto it = authorizations_.find(f[1]);
    if (it == authorizations_.end()) return false;
    // The stored payload is the reference: it also proves the checksum is untampered.
    return it->second->getQrCode() == payload && it->second->isValid(today(currentDate));
}

std::string PaymentGateway::getRejectionReason(const std::string& id) const {
    auto it = rejectionReasons_.find(id);
    return it == rejectionReasons_.end() ? "" : it->second;
}

// ---------------------------------------------------------------------------
// persistence
// ---------------------------------------------------------------------------
void PaymentGateway::save() const {
    makeDirectory(dataDirectory_);
    std::ofstream a(dataDirectory_ + "/authorizations.txt");
    std::ofstream p(dataDirectory_ + "/payments.txt");
    if (!a || !p) throw std::runtime_error("Cannot write data files in " + dataDirectory_);
    for (const auto& kv : authorizations_) {
        a << kv.second->serialize();
        auto r = rejectionReasons_.find(kv.first);
        if (r != rejectionReasons_.end()) a << "\t" << r->second;
        a << "\n";
    }
    for (const auto& pay : payments_) p << pay.serialize() << "\n";
}

void PaymentGateway::load() {
    authorizations_.clear();
    payments_.clear();
    rejectionReasons_.clear();
    counters_.clear();

    std::ifstream a(dataDirectory_ + "/authorizations.txt");
    std::string line;
    while (std::getline(a, line)) {
        if (strutil::trim(line).empty()) continue;
        std::string reason;
        size_t tab = line.find('\t');
        if (tab != std::string::npos) { reason = line.substr(tab + 1); line = line.substr(0, tab); }
        auto auth = ParkingAuthorization::deserialize(line);
        authorizations_[auth->getAuthorizationId()] = auth;
        if (!reason.empty()) rejectionReasons_[auth->getAuthorizationId()] = reason;
        std::string prefix = auth->getAuthorizationId().substr(0, 3);
        counters_[prefix] = std::max(counters_[prefix], std::stoi(auth->getAuthorizationId().substr(4)));
    }

    std::ifstream p(dataDirectory_ + "/payments.txt");
    while (std::getline(p, line)) {
        if (strutil::trim(line).empty()) continue;
        Payment pay = Payment::deserialize(line);
        counters_["PAY"] = std::max(counters_["PAY"], std::stoi(pay.getPaymentId().substr(4)));
        payments_.push_back(pay);
    }
}
