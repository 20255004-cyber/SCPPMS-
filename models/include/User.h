#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    std::string userId;       // e.g., STU12345 or STF54321
    std::string name;
    std::string email;
    std::string passwordHash;
    std::string role;         // "Student", "Staff", "Admin"
    std::string registrationDate;
    bool isActive;

public:
    User(const std::string& id, const std::string& name, const std::string& email,
         const std::string& pwdHash, const std::string& role, const std::string& date, bool active = true);
    virtual ~User() = default;

    // Getters and Setters
    std::string getUserId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getPasswordHash() const;
    std::string getRole() const;
    std::string getRegistrationDate() const;
    bool getIsActive() const;

    void setName(const std::string& newName);
    void setEmail(const std::string& newEmail);
    void setPasswordHash(const std::string& newHash);
    void setIsActive(bool active);

    virtual void displayInfo() const;
    bool verifyPassword(const std::string& rawPassword) const;
};

#endif // USER_H
