#ifndef SECURITY_OFFICER_H
#define SECURITY_OFFICER_H

#include "../../models/include/User.h"
#include "../../models/include/Vehicle.h"
#include "../../models/include/Violation.h"
#include "../../models/include/Fine.h"
#include "../../models/include/Appeal.h"
#include <fstream>
#include <string>
#include <vector>

// SecurityOfficer is a User (inheritance) and the controller for enforcement:
// recording violations (UC-12), fines (UC-09, UC-10) and appeals (UC-11).
// Functions return "" or false when something fails; getLastMessage() says why.
class SecurityOfficer : public User {
private:
    struct Notification {
        std::string ownerId;
        std::string message;
    };

    std::string officerId;
    std::vector<Violation> violations;
    std::vector<Fine> fines;
    std::vector<Appeal> appeals;
    std::vector<Notification> notifications;
    int receiptCount;
    std::string lastMessage;

    std::string addViolation(const std::string& plateNumber, const std::string& vehicleId,
                             const std::string& ownerId, const std::string& type,
                             const std::string& location, const std::string& photoPath,
                             const std::string& dateTime);
    void notify(const std::string& ownerId, const std::string& message);
    Fine* findFine(const std::string& fineId);
    Appeal* findAppeal(const std::string& appealId);

    static std::string makeId(const std::string& prefix, int number);
    static bool isCardAccepted(const std::string& cardNumber);
    static bool isValidDate(const std::string& date);
    static std::string addDays(const std::string& date, int days);
    static std::string currentDateTime();
    static std::vector<std::string> splitCsv(const std::string& line);
    static void writeRecord(std::ofstream& file, const EnforcementRecord& record);

public:
    SecurityOfficer(const std::string& id, const std::string& name, const std::string& email,
                    const std::string& pwdHash, const std::string& regDate);

    std::string getOfficerId() const;
    std::string getLastMessage() const;
    void displayInfo() const override;

    // From the class diagram
    std::string recordViolation(const Vehicle& vehicle, const std::string& type,
                                const std::string& location, const std::string& photoPath,
                                const std::string& dateTime = "");
    bool verifyAuthorization(const Vehicle& vehicle) const;

    // For a car that is not registered: the violation is saved, but no owner
    // can be notified (UC-12 A2).
    std::string recordViolationByPlate(const std::string& plateNumber, const std::string& type,
                                       const std::string& location, const std::string& photoPath,
                                       const std::string& dateTime = "");

    // Fines (UC-09 View Fine Details, UC-10 Pay Fine)
    std::vector<Fine> getFinesForOwner(const std::string& ownerId) const;
    bool payFine(const std::string& fineId, const std::string& cardNumber,
                 const std::string& paymentDate = "");
    int updateOverdueFines(const std::string& today = "");

    // Appeals (UC-11 Submit Fine Appeal, Review Appeals)
    std::string submitAppeal(const std::string& fineId, const std::string& reason,
                             const std::string& date = "");
    std::vector<Appeal> getAppealsUnderReview() const;
    bool reviewAppeal(const std::string& appealId, bool accepted);

    // Lookups. They return nullptr if nothing is found.
    const Violation* getViolation(const std::string& violationId) const;
    const Fine* getFine(const std::string& fineId) const;
    const Fine* getFineForViolation(const std::string& violationId) const;
    const Appeal* getAppeal(const std::string& appealId) const;
    std::vector<std::string> getNotificationsFor(const std::string& ownerId) const;
    int getViolationCount() const;

    // Data management: violations.csv, fines.csv and appeals.csv in the folder
    bool saveToFiles(const std::string& folder = "database") const;
    bool loadFromFiles(const std::string& folder = "database");
};

#endif // SECURITY_OFFICER_H
