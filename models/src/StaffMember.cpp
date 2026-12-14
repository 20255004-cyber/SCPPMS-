#include "StaffMember.h"
#include "../include/StaffMember.h"
#include <iostream>

StaffMember::StaffMember(const std::string& id, const std::string& name, const std::string& email,
                         const std::string& pwdHash, const std::string& dept, const std::string& desig,
                         const std::string& accessLevel, const std::string& regDate)
    : User(id, name, email, pwdHash, "Staff", regDate),
      staffId(id), department(dept), designation(desig), facultyAccessLevel(accessLevel) {}

std::string StaffMember::getStaffId() const { return staffId; }
std::string StaffMember::getDepartment() const { return department; }
std::string StaffMember::getDesignation() const { return designation; }
std::string StaffMember::getFacultyAccessLevel() const { return facultyAccessLevel; }

void StaffMember::setDepartment(const std::string& dept) { department = dept; }
void StaffMember::setDesignation(const std::string& desig) { designation = desig; }
void StaffMember::setFacultyAccessLevel(const std::string& accessLevel) { facultyAccessLevel = accessLevel; }

void StaffMember::displayInfo() const {
    User::displayInfo();
    std::cout << "  ↳ Staff ID: " << staffId 
              << " | Dept: " << department 
              << " | Designation: " << designation 
              << " | Access Level: " << facultyAccessLevel << "\n";
}

