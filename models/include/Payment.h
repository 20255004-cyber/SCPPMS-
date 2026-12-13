#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>

enum class PaymentMethod { CARD, WALLET };
enum class PaymentStatus { PENDING, SUCCESS, FAILED, REFUNDED };

std::string   toString(PaymentMethod method);
std::string   toString(PaymentStatus status);
PaymentMethod paymentMethodFromString(const std::string& text);   // throws std::invalid_argument
PaymentStatus paymentStatusFromString(const std::string& text);   // throws std::invalid_argument

// A single payment attempt for one permit / visitor pass.
// No real bank is contacted (out of scope in Phase 1): process() simulates it.
//
// Simulation rules (documented so the team can test them):
//   CARD   : 16 digits (spaces/dashes ignored); a number ending in 0000 is declined
//   WALLET : 11-digit Egyptian mobile number starting with 01; ending in 0000 is declined
class Payment {
public:
    Payment(std::string paymentId, std::string authorizationId, double amount, PaymentMethod method);

    const std::string& getPaymentId() const       { return paymentId_; }
    const std::string& getAuthorizationId() const { return authorizationId_; }
    double             getAmount() const          { return amount_; }
    PaymentMethod      getMethod() const          { return method_; }
    PaymentStatus      getStatus() const          { return status_; }
    const std::string& getTimestamp() const       { return timestamp_; }
    const std::string& getAccountLast4() const    { return accountLast4_; }
    const std::string& getFailureReason() const   { return failureReason_; }

    // Simulated payment. Returns true on success. Only a PENDING payment can be processed.
    // The full account number is never stored - only the last 4 digits.
    bool process(const std::string& accountNumber);

    // Refund after a rejected request. Only SUCCESS payments can be refunded.
    bool refund();

    std::string serialize() const;
    static Payment deserialize(const std::string& line);

private:
    Payment() = default;

    std::string   paymentId_;
    std::string   authorizationId_;
    double        amount_ = 0.0;
    PaymentMethod method_ = PaymentMethod::CARD;
    PaymentStatus status_ = PaymentStatus::PENDING;
    std::string   timestamp_;
    std::string   accountLast4_;
    std::string   failureReason_;
};

#endif
