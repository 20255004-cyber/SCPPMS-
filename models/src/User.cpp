#include "../include/User.h"
#include <iostream>

User::User(const std::string& id, const std::string& name, const std::string& email,
           const std::string& pwdHash, const std::string& role, const std::string& date, bool active)
    : userId(id), name(name), email(email), passwordHash(pwdHash), role(role), registrationDate(date), isActive(active) {}

std::string User::getUserId() const { return userId; }
std::string User::getName() const { return name; }
std::string User::getEmail() const { return email; }
std::string User::getPasswordHash() const { return passwordHash; }
std::string User::getRole() const { return role; }
std::string User::getRegistrationDate() const { return registrationDate; }
bool User::getIsActive() const { return isActive; }

void User::setName(const std::string& newName) { name = newName; }
void User::setEmail(const std::string& newEmail) { email = newEmail; }
void User::setPasswordHash(const std::string& newHash) { passwordHash = newHash; }
void User::setIsActive(bool active) { isActive = active; }

void User::displayInfo() const {
    std::cout << "[" << role << "] ID: " << userId 
              << " | Name: " << name 
              << " | Email: " << email 
              << " | Active: " << (isActive ? "Yes" : "No") << "\n";
}

bool User::verifyPassword(const std::string& rawPassword) const {
    // Basic verification logic (in real life, match salt + SHA256)
    return passwordHash == rawPassword;
}
