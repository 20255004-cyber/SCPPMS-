#ifndef STAFF_MEMBER_H
#define STAFF_MEMBER_H

#include "User.h"
#include <string>

class StaffMember : public User {
private:
    std::string staffId; // STFxxxxx
    std::string department;
    std::string designation; // e.g., Professor, Admin Staff, Security
    std::string facultyAccessLevel;

public:
    StaffMember(const std::string& id, const std::string& name, const std::string& email,
                const std::string& pwdHash, const std::string& dept, const std::string& desig,
                const std::string& accessLevel, const std::string& regDate);

    std::string getStaffId() const;
    std::string getDepartment() const;
    std::string getDesignation() const;
    std::string getFacultyAccessLevel() const;

    void setDepartment(const std::string& dept);
    void setDesignation(const std::string& desig);
    void setFacultyAccessLevel(const std::string& accessLevel);

    void displayInfo() const override;
};

#endif // STAFF_MEMBER_H
