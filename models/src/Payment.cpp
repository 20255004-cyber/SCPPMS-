#include "Payment.h"

#include "DateUtils.h"
#include "StringUtils.h"

#include <cctype>
#include <stdexcept>
#include <vector>

std::string toString(PaymentMethod m) { return m == PaymentMethod::CARD ? "CARD" : "WALLET"; }

std::string toString(PaymentStatus s) {
    switch (s) {
        case PaymentStatus::PENDING:  return "PENDING";
        case PaymentStatus::SUCCESS:  return "SUCCESS";
        case PaymentStatus::FAILED:   return "FAILED";
        case PaymentStatus::REFUNDED: return "REFUNDED";
    }
    return "UNKNOWN";
}

PaymentMethod paymentMethodFromString(const std::string& t) {
    if (t == "CARD")   return PaymentMethod::CARD;
    if (t == "WALLET") return PaymentMethod::WALLET;
    throw std::invalid_argument("Unknown payment method: " + t);
}

PaymentStatus paymentStatusFromString(const std::string& t) {
    if (t == "PENDING")  return PaymentStatus::PENDING;
    if (t == "SUCCESS")  return PaymentStatus::SUCCESS;
    if (t == "FAILED")   return PaymentStatus::FAILED;
    if (t == "REFUNDED") return PaymentStatus::REFUNDED;
    throw std::invalid_argument("Unknown payment status: " + t);
}

Payment::Payment(std::string paymentId, std::string authorizationId, double amount, PaymentMethod method)
    : paymentId_(std::move(paymentId)),
      authorizationId_(std::move(authorizationId)),
      amount_(amount),
      method_(method),
      status_(PaymentStatus::PENDING),
      timestamp_(dateutil::nowTimestamp()) {
    if (paymentId_.empty() || authorizationId_.empty())
        throw std::invalid_argument("Payment and authorization ids are required");
    if (amount_ <= 0.0) throw std::invalid_argument("Payment amount must be positive");
}

bool Payment::process(const std::string& accountNumber) {
    if (status_ != PaymentStatus::PENDING)
        throw std::logic_error("Payment " + paymentId_ + " was already processed (" + toString(status_) + ")");

    std::string digits;
    for (char c : accountNumber) {
        if (std::isdigit(static_cast<unsigned char>(c))) digits += c;
        else if (c != ' ' && c != '-') {
            failureReason_ = "Account number contains invalid characters";
            status_ = PaymentStatus::FAILED;
            return false;
        }
    }

    if (method_ == PaymentMethod::CARD && digits.size() != 16) {
        failureReason_ = "Card number must have 16 digits";
    } else if (method_ == PaymentMethod::WALLET && (digits.size() != 11 || digits.compare(0, 2, "01") != 0)) {
        failureReason_ = "Wallet number must be an 11-digit mobile number starting with 01";
    } else if (digits.compare(digits.size() - 4, 4, "0000") == 0) {
        failureReason_ = "Payment declined by the (simulated) bank";
    }

    timestamp_ = dateutil::nowTimestamp();
    if (!failureReason_.empty()) {
        status_ = PaymentStatus::FAILED;
        return false;
    }
    accountLast4_ = digits.substr(digits.size() - 4);
    status_ = PaymentStatus::SUCCESS;
    return true;
}

bool Payment::refund() {
    if (status_ != PaymentStatus::SUCCESS) return false;
    status_ = PaymentStatus::REFUNDED;
    return true;
}

std::string Payment::serialize() const {
    return paymentId_ + "|" + authorizationId_ + "|" + std::to_string(amount_) + "|" + toString(method_) +
           "|" + toString(status_) + "|" + timestamp_ + "|" + accountLast4_ + "|" +
           strutil::sanitize(failureReason_);
}

Payment Payment::deserialize(const std::string& line) {
    std::vector<std::string> f = strutil::split(line);
    if (f.size() < 8) throw std::invalid_argument("Corrupted payment record: " + line);
    Payment p;
    p.paymentId_ = f[0];
    p.authorizationId_ = f[1];
    p.amount_ = std::stod(f[2]);
    p.method_ = paymentMethodFromString(f[3]);
    p.status_ = paymentStatusFromString(f[4]);
    p.timestamp_ = f[5];
    p.accountLast4_ = f[6];
    p.failureReason_ = f[7];
    return p;
}
