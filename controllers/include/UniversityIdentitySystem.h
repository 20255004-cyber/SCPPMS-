#ifndef UNIVERSITY_IDENTITY_SYSTEM_H
#define UNIVERSITY_IDENTITY_SYSTEM_H

#include <string>
#include "DatabaseManager.h"

class UniversityIdentitySystem {
private:
    DatabaseManager& database;

public:
    explicit UniversityIdentitySystem(DatabaseManager& databaseManager);

    bool registerVisitor(
        const std::string& staffId,
        const std::string& fullName,
        const std::string& nationalId,
        const std::string& visitPurpose,
        const std::string& email,
        const std::string& phone,
        const std::string& passwordHash,
        const std::string& plateNumber,
        const std::string& vehicleModel,
        const std::string& vehicleColor,
        std::string& outVisitorId
    );

    bool requestOneDayPass(
        const std::string& visitorId,
        const std::string& plateNumber,
        const std::string& validDate,
        std::string& outPassId
    );

    bool approveOneDayPass(
        const std::string& adminId,
        const std::string& passId
    );

    bool rejectOneDayPass(
        const std::string& adminId,
        const std::string& passId
    );
};

#endif
