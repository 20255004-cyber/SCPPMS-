#include "../include/Visitor.h"

Visitor::Visitor(const std::string& visitorId, const std::string& fullName,
                 const std::string& nationalId, const std::string& visitPurpose,
                 const std::string& hostStaffId)
    : visitorId(visitorId), fullName(fullName), nationalId(nationalId),
      visitPurpose(visitPurpose), hostStaffId(hostStaffId) {}

std::string Visitor::getVisitorId() const { return visitorId; }
std::string Visitor::getFullName() const { return fullName; }
std::string Visitor::getNationalId() const { return nationalId; }
std::string Visitor::getVisitPurpose() const { return visitPurpose; }
std::string Visitor::getHostStaffId() const { return hostStaffId; }

std::string Visitor::formatId(int number) {
    std::string digits = std::to_string(number);
    while (digits.size() < 5) digits = "0" + digits;
    return "VIS" + digits;
}

bool Visitor::hasRequiredFields() const {
    return !fullName.empty() && !nationalId.empty() &&
           !visitPurpose.empty() && !hostStaffId.empty();
}
