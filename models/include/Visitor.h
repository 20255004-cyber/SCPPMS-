/**
 * file Visitor.h
 * brief Declares the Visitor model: a campus guest pre-registered by a staff
 *        member. Fields match the `visitors` table in database/schema.sql.
 */

#ifndef VISITOR_H
#define VISITOR_H

#include <string>

class Visitor {
private:
    std::string visitorId;      // VIS00001  (visitors.user_id)
    std::string fullName;
    std::string nationalId;     // visitors.national_id
    std::string visitPurpose;   // visitors.visit_purpose
    std::string hostStaffId;    // STF00001  (visitors.host_staff_id)

public:
    Visitor() = default;
    Visitor(const std::string& visitorId, const std::string& fullName,
            const std::string& nationalId, const std::string& visitPurpose,
            const std::string& hostStaffId);

    std::string getVisitorId() const;
    std::string getFullName() const;
    std::string getNationalId() const;
    std::string getVisitPurpose() const;
    std::string getHostStaffId() const;

    // Builds "VIS00001" from a number
    static std::string formatId(int number);

    // true if every required field is filled (no empty strings)
    bool hasRequiredFields() const;
};

#endif // VISITOR_H
