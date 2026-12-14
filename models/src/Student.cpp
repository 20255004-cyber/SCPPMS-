#include "../include/Student.h"
#include <iostream>

Student::Student(const std::string& id, const std::string& name, const std::string& email,
                 const std::string& pwdHash, const std::string& major, const std::string& year,
                 const std::string& regDate, bool eligible)
    : User(id, name, email, pwdHash, "Student", regDate),
      studentId(id), major(major), academicYear(year), permitEligibility(eligible) {}

std::string Student::getStudentId() const { return studentId; }
std::string Student::getMajor() const { return major; }
std::string Student::getAcademicYear() const { return academicYear; }
bool Student::isPermitEligible() const { return permitEligibility; }

void Student::setMajor(const std::string& newMajor) { major = newMajor; }
void Student::setAcademicYear(const std::string& newYear) { academicYear = newYear; }
void Student::setPermitEligibility(bool eligible) { permitEligibility = eligible; }

void Student::displayInfo() const {
    User::displayInfo();
    std::cout << "  ↳ Student ID: " << studentId 
              << " | Major: " << major 
              << " | Year: " << academicYear 
              << " | Eligible for Permit: " << (permitEligibility ? "Yes" : "No") << "\n";
}
