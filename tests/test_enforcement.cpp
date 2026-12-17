// Unit tests for the enforcement module (violations, fines and appeals).
// They run the Section 10 acceptance tests AT-09, AT-10 and AT-11 automatically,
// plus the alternative flows from UC-10, UC-11 and UC-12.
//
// Build and run from the project folder:
//   g++ -std=c++17 -Imodels/include tests/test_enforcement.cpp models/src/EnforcementRecord.cpp
//       models/src/Violation.cpp models/src/Fine.cpp models/src/Appeal.cpp models/src/User.cpp
//       models/src/Vehicle.cpp controllers/src/SecurityOfficer.cpp -o test_enforcement
//   ./test_enforcement

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "../controllers/include/SecurityOfficer.h"
#include <cstdio>
#include <iostream>
#include <sstream>

static SecurityOfficer makeOfficer() {
    return SecurityOfficer("OFF001", "Ahmed Ali", "ahmed.ali@cu.edu.eg", "pass123", "2026-09-01");
}

static Vehicle makeCar() {
    return Vehicle("VEH001", "ABC 1234", "Toyota", "Corolla", "White", "STU12345");
}

static bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

// ---------------- Section 10 acceptance tests ----------------

TEST_CASE("AT-09 (FR7): an officer records a violation and the owner is notified") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();

    std::string violationId = officer.recordViolation(car, "No Permit", "Zone A",
                                                      "photos/abc1234.jpg", "2026-12-17 10:30");

    REQUIRE(violationId == "VIO-0001");
    const Violation* violation = officer.getViolation(violationId);
    REQUIRE(violation != nullptr);
    CHECK(violation->getPlateNumber() == "ABC 1234");
    CHECK(violation->getType() == "No Permit");
    CHECK(violation->getLocation() == "Zone A");
    CHECK(violation->getPhotoPath() == "photos/abc1234.jpg");
    CHECK(violation->getDateTime() == "2026-12-17 10:30");
    CHECK(violation->getStatus() == Violation::OWNER_NOTIFIED);

    std::vector<std::string> messages = officer.getNotificationsFor("STU12345");
    REQUIRE(messages.size() == 1);
    CHECK(contains(messages[0], "VIO-0001"));
    CHECK(contains(messages[0], "ABC 1234"));

    const Fine* fine = officer.getFineForViolation(violationId);
    REQUIRE(fine != nullptr);
    CHECK(fine->getStatus() == Fine::UNPAID);
    CHECK(fine->getAmount() == doctest::Approx(300.0));
    CHECK(fine->getDueDate() == "2026-12-31");
}

TEST_CASE("AT-10 (FR8): a user pays a fine online and gets a receipt") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();
    officer.recordViolation(car, "Wrong Zone", "Zone B", "", "2026-12-17 11:00");

    bool paid = officer.payFine("FIN-0001", "4111 1111 1111 1111", "2026-12-18");

    CHECK(paid);
    const Fine* fine = officer.getFine("FIN-0001");
    REQUIRE(fine != nullptr);
    CHECK(fine->getStatus() == Fine::PAID);
    CHECK(fine->getReceiptNumber() == "RCPT-0001");
    CHECK(fine->getPaidDate() == "2026-12-18");
    CHECK(contains(fine->getReceipt(), "RCPT-0001"));
    CHECK(contains(fine->getReceipt(), "150.00 EGP"));

    std::vector<std::string> messages = officer.getNotificationsFor("STU12345");
    REQUIRE(messages.size() == 2);
    CHECK(contains(messages[1], "RCPT-0001"));
}

TEST_CASE("AT-11 (FR8): a user sends an appeal, it is saved as under review and the admin can see it") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();
    officer.recordViolation(car, "No Permit", "Zone A", "", "2026-12-17 10:30");

    std::string appealId = officer.submitAppeal("FIN-0001", "My permit was valid that day.",
                                                "2026-12-18 09:00");

    REQUIRE(appealId == "APL-0001");
    const Appeal* appeal = officer.getAppeal(appealId);
    REQUIRE(appeal != nullptr);
    CHECK(appeal->getStatus() == Appeal::UNDER_REVIEW);
    CHECK(appeal->getReason() == "My permit was valid that day.");
    CHECK(officer.getFine("FIN-0001")->getStatus() == Fine::UNDER_REVIEW);

    std::vector<Appeal> queue = officer.getAppealsUnderReview();
    REQUIRE(queue.size() == 1);
    CHECK(queue[0].getId() == "APL-0001");
}

// ---------------- Alternative flows ----------------

TEST_CASE("UC-12 A1: a violation with missing details is not recorded") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();

    CHECK(officer.recordViolation(car, "", "Zone A", "", "2026-12-17 10:30") == "");
    CHECK(officer.recordViolation(car, "No Permit", "  ", "", "2026-12-17 10:30") == "");
    CHECK(officer.getViolationCount() == 0);
    CHECK(officer.getLastMessage() != "");
}

TEST_CASE("UC-12 A2: an unregistered car is recorded but no owner is notified") {
    SecurityOfficer officer = makeOfficer();

    std::string violationId = officer.recordViolationByPlate("XYZ 999", "Blocking Fire Hydrant",
                                                             "Main Gate", "", "2026-12-17 12:00");

    REQUIRE(violationId == "VIO-0001");
    CHECK(officer.getViolation(violationId)->getStatus() == Violation::RECORDED);
    const Fine* fine = officer.getFineForViolation(violationId);
    REQUIRE(fine != nullptr);
    CHECK(fine->getStatus() == Fine::RECORDED);
    CHECK(fine->getAmount() == doctest::Approx(500.0));
    CHECK(officer.payFine(fine->getId(), "4111111111111111", "2026-12-18") == false);
    CHECK(officer.recordViolationByPlate("??", "No Permit", "Zone A", "", "2026-12-17 12:00") == "");
}

TEST_CASE("UC-10 A1 and A3: a declined payment keeps the fine unpaid, and a paid fine cannot be paid again") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();
    officer.recordViolation(car, "No Permit", "Zone A", "", "2026-12-17 10:30");

    CHECK(officer.payFine("FIN-0001", "4111111111110000", "2026-12-18") == false);
    CHECK(officer.getFine("FIN-0001")->getStatus() == Fine::UNPAID);
    CHECK(officer.payFine("FIN-0001", "12345", "2026-12-18") == false);

    CHECK(officer.payFine("FIN-0001", "4111111111111111", "2026-12-18"));
    CHECK(officer.payFine("FIN-0001", "4111111111111111", "2026-12-18") == false);
    CHECK(officer.getLastMessage() == "This fine is already paid.");
}

TEST_CASE("UC-11 A1 and A2: an empty reason or a second appeal is refused") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();
    officer.recordViolation(car, "No Permit", "Zone A", "", "2026-12-17 10:30");

    CHECK(officer.submitAppeal("FIN-0001", "   ", "2026-12-18 09:00") == "");
    CHECK(officer.submitAppeal("FIN-0001", "I had a permit.", "2026-12-18 09:00") == "APL-0001");
    CHECK(officer.submitAppeal("FIN-0001", "Again", "2026-12-18 10:00") == "");
    CHECK(officer.getAppealsUnderReview().size() == 1);
}

TEST_CASE("Review Appeals: accepted cancels the fine, rejected makes it unpaid again") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();
    officer.recordViolation(car, "No Permit", "Zone A", "", "2026-12-17 10:30");
    officer.recordViolation(car, "Wrong Zone", "Zone B", "", "2026-12-17 11:00");
    std::string first = officer.submitAppeal("FIN-0001", "I had a permit.", "2026-12-18 09:00");
    std::string second = officer.submitAppeal("FIN-0002", "The sign was hidden.", "2026-12-18 09:05");

    CHECK(officer.reviewAppeal(first, true));
    CHECK(officer.getAppeal(first)->getStatus() == Appeal::ACCEPTED);
    CHECK(officer.getFine("FIN-0001")->getStatus() == Fine::CANCELLED);

    CHECK(officer.reviewAppeal(second, false));
    CHECK(officer.getAppeal(second)->getStatus() == Appeal::REJECTED);
    CHECK(officer.getFine("FIN-0002")->getStatus() == Fine::UNPAID);

    CHECK(officer.reviewAppeal(first, false) == false);
    CHECK(officer.getAppealsUnderReview().empty());
}

TEST_CASE("Overdue: an unpaid fine after its due date becomes overdue and adds the late fee") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();
    officer.recordViolation(car, "No Permit", "Zone A", "", "2026-12-17 10:30");

    CHECK(officer.updateOverdueFines("2026-12-31") == 0);
    CHECK(officer.updateOverdueFines("2027-01-05") == 1);
    const Fine* fine = officer.getFine("FIN-0001");
    CHECK(fine->getStatus() == Fine::OVERDUE);
    CHECK(fine->getAmountDue() == doctest::Approx(350.0));
    CHECK(officer.submitAppeal("FIN-0001", "Too late to appeal?", "2027-01-05 09:00") == "");

    CHECK(officer.payFine("FIN-0001", "4111111111111111", "2027-01-05"));
    CHECK(officer.getFine("FIN-0001")->getPaidAmount() == doctest::Approx(350.0));
}

TEST_CASE("UC-09: a user only sees their own fines") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car1 = makeCar();
    Vehicle car2("VEH002", "DEF 5678", "Hyundai", "Elantra", "Black", "STF54321");
    officer.recordViolation(car1, "No Permit", "Zone A", "", "2026-12-17 10:30");
    officer.recordViolation(car2, "Wrong Zone", "Zone C", "", "2026-12-17 10:45");
    officer.recordViolation(car1, "Expired Permit", "Zone A", "", "2026-12-17 11:00");

    CHECK(officer.getFinesForOwner("STU12345").size() == 2);
    CHECK(officer.getFinesForOwner("STF54321").size() == 1);
    CHECK(officer.getFinesForOwner("NOBODY").empty());
}

// ---------------- OOP and data management ----------------

TEST_CASE("Inheritance and polymorphism: a SecurityOfficer used through a User pointer") {
    SecurityOfficer officer = makeOfficer();
    User* user = &officer;

    std::ostringstream captured;
    std::streambuf* original = std::cout.rdbuf(captured.rdbuf());
    user->displayInfo();
    std::cout.rdbuf(original);

    CHECK(user->getRole() == "Security");
    CHECK(contains(captured.str(), "Officer ID: OFF001"));
}

TEST_CASE("verifyAuthorization: only approved vehicles are authorized") {
    SecurityOfficer officer = makeOfficer();
    Vehicle approved = makeCar();
    Vehicle revoked("VEH003", "GHI 1111", "Kia", "Rio", "Red", "STU22222", "Revoked");

    CHECK(officer.verifyAuthorization(approved));
    CHECK(officer.verifyAuthorization(revoked) == false);
}

TEST_CASE("Data management: records are saved to CSV files and loaded back") {
    SecurityOfficer officer = makeOfficer();
    Vehicle car = makeCar();
    officer.recordViolation(car, "No Permit", "Zone A, near gate 2", "", "2026-12-17 10:30");
    officer.recordViolation(car, "Wrong Zone", "Zone B", "", "2026-12-17 11:00");
    officer.payFine("FIN-0002", "4111111111111111", "2026-12-18");
    officer.submitAppeal("FIN-0001", "I had a permit, check the gate log.", "2026-12-18 09:00");
    REQUIRE(officer.saveToFiles("."));

    SecurityOfficer loaded = makeOfficer();
    REQUIRE(loaded.loadFromFiles("."));
    std::remove("./violations.csv");
    std::remove("./fines.csv");
    std::remove("./appeals.csv");

    CHECK(loaded.getViolationCount() == 2);
    CHECK(loaded.getViolation("VIO-0001")->getLocation() == "Zone A  near gate 2");
    CHECK(loaded.getFine("FIN-0001")->getStatus() == Fine::UNDER_REVIEW);
    CHECK(loaded.getFine("FIN-0002")->getStatus() == Fine::PAID);
    CHECK(loaded.getFine("FIN-0002")->getReceiptNumber() == "RCPT-0001");
    CHECK(loaded.getAppealsUnderReview().size() == 1);

    CHECK(loaded.recordViolation(car, "Expired Permit", "Zone A", "", "2026-12-19 08:00") == "VIO-0003");
    CHECK(loaded.payFine("FIN-0003", "4111111111111111", "2026-12-19"));
    CHECK(loaded.getFine("FIN-0003")->getReceiptNumber() == "RCPT-0002");
}
