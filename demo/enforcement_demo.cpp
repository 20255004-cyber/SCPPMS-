// Demo of the enforcement module, used for manual testing (AT-09, AT-10, AT-11).
//
// Build and run from the project folder:
//   g++ -std=c++17 -Imodels/include demo/enforcement_demo.cpp models/src/EnforcementRecord.cpp
//       models/src/Violation.cpp models/src/Fine.cpp models/src/Appeal.cpp models/src/User.cpp
//       models/src/Vehicle.cpp controllers/src/SecurityOfficer.cpp -o enforcement_demo
//   ./enforcement_demo

#include "../controllers/include/SecurityOfficer.h"
#include <iostream>

static void title(const std::string& text) {
    std::cout << "\n=== " << text << " ===\n";
}

// Works for a Violation, a Fine or an Appeal: display() is virtual (polymorphism).
static void show(const EnforcementRecord& record) {
    std::cout << "  ";
    record.display();
}

static void showInbox(const SecurityOfficer& officer, const std::string& ownerId) {
    std::vector<std::string> messages = officer.getNotificationsFor(ownerId);
    for (size_t i = 0; i < messages.size(); i++) {
        std::cout << "  [Inbox of " << ownerId << "] " << messages[i] << "\n";
    }
}

int main() {
    SecurityOfficer officer("OFF001", "Ahmed Ali", "ahmed.ali@cu.edu.eg", "pass123", "2026-09-01");
    Vehicle car("VEH001", "ABC 1234", "Toyota", "Corolla", "White", "STU12345");

    title("Security officer");
    User* user = &officer;     // a SecurityOfficer used as a User: its own displayInfo() runs
    user->displayInfo();

    title("AT-09: record a violation and notify the owner");
    std::string violationId = officer.recordViolation(car, "No Permit", "Zone A",
                                                      "photos/abc1234.jpg", "2026-12-17 10:30");
    std::cout << officer.getLastMessage() << "\n";
    show(*officer.getViolation(violationId));
    show(*officer.getFineForViolation(violationId));
    showInbox(officer, "STU12345");

    title("AT-10: pay the fine online");
    officer.payFine("FIN-0001", "4111 1111 1111 0000", "2026-12-18");
    std::cout << "Card ending in 0000: " << officer.getLastMessage() << "\n";
    officer.payFine("FIN-0001", "4111 1111 1111 1111", "2026-12-18");
    std::cout << "Valid card: " << officer.getLastMessage() << "\n";
    show(*officer.getFine("FIN-0001"));

    title("AT-11: send an appeal against a fine");
    officer.recordViolation(car, "Wrong Zone", "Zone B", "", "2026-12-17 11:00");
    std::string appealId = officer.submitAppeal("FIN-0002", "The zone sign was covered.",
                                                "2026-12-18 09:00");
    std::cout << officer.getLastMessage() << "\n";
    std::cout << "The admin sees these appeals under review:\n";
    std::vector<Appeal> queue = officer.getAppealsUnderReview();
    for (size_t i = 0; i < queue.size(); i++) {
        show(queue[i]);
    }

    title("The admin reviews the appeal");
    officer.reviewAppeal(appealId, true);
    std::cout << officer.getLastMessage() << "\n";
    show(*officer.getFine("FIN-0002"));

    title("A fine that is not paid on time");
    officer.recordViolation(car, "Expired Permit", "Zone A", "", "2026-12-17 12:00");
    officer.updateOverdueFines("2027-01-05");
    std::cout << officer.getLastMessage() << "\n";
    show(*officer.getFine("FIN-0003"));

    title("UC-09: all fines of student STU12345");
    std::vector<Fine> myFines = officer.getFinesForOwner("STU12345");
    for (size_t i = 0; i < myFines.size(); i++) {
        show(myFines[i]);
    }

    title("Save the data");
    if (officer.saveToFiles("database")) {
        std::cout << "Saved to database/violations.csv, database/fines.csv and database/appeals.csv\n";
    } else {
        std::cout << "Could not save. Run the demo from the project folder.\n";
    }
    return 0;
}
