#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include <string>

class Student : public User {
private:
    std::string studentId; // STUxxxxx
    std::string major;
    std::string academicYear;
    bool permitEligibility;

public:
    Student(const std::string& id, const std::string& name, const std::string& email,
            const std::string& pwdHash, const std::string& major, const std::string& year,
            const std::string& regDate, bool eligible = true);

    std::string getStudentId() const;
    std::string getMajor() const;
    std::string getAcademicYear() const;
    bool isPermitEligible() const;

    void setMajor(const std::string& newMajor);
    void setAcademicYear(const std::string& newYear);
    void setPermitEligibility(bool eligible);

    void displayInfo() const override;
};

#endif // STUDENT_H
