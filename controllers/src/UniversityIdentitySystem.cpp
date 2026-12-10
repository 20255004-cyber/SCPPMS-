#include "../include/UniversityIdentitySystem.h"
#include "../../models/include/Visitor.h"
#include "../../models/include/VisitorPass.h"

#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>

using namespace std;

namespace {
    int visitorCounter = 1;
    int passCounter = 1;

    string escapeSQL(const string& value) {
        string result;

        for (char c : value) {
            if (c == '\'')
                result += "''";
            else
                result += c;
        }

        return result;
    }
}

UniversityIdentitySystem::UniversityIdentitySystem(
    DatabaseManager& databaseManager
) : database(databaseManager) {}


bool UniversityIdentitySystem::registerVisitor(
    const string& staffId,
    const string& fullName,
    const string& nationalId,
    const string& visitPurpose,
    const string& email,
    const string& phone,
    const string& passwordHash,
    const string& plateNumber,
    const string& vehicleModel,
    const string& vehicleColor,
    string& outVisitorId
) {
    Visitor visitor(
        Visitor::formatId(visitorCounter),
        fullName,
        nationalId,
        visitPurpose,
        staffId
    );

    if (!visitor.hasRequiredFields() ||
        email.empty() || passwordHash.empty() ||
        plateNumber.empty() || vehicleModel.empty() ||
        vehicleColor.empty()) {
        return false;
    }

    string id = visitor.getVisitorId();

    string sql =
        "BEGIN TRANSACTION;"

        "INSERT INTO users "
        "(user_id, full_name, email, phone, password_hash, role) "
        "VALUES ('" + id + "', '" + escapeSQL(fullName) +
        "', '" + escapeSQL(email) + "', '" +
        escapeSQL(phone) + "', '" + escapeSQL(passwordHash) +
        "', 'VISITOR');"

        "INSERT INTO visitors "
        "(user_id, national_id, visit_purpose, host_staff_id) "
        "VALUES ('" + id + "', '" + escapeSQL(nationalId) +
        "', '" + escapeSQL(visitPurpose) +
        "', '" + escapeSQL(staffId) + "');"

        "INSERT INTO vehicles "
        "(plate_number, owner_id, model, color) "
        "VALUES ('" + escapeSQL(plateNumber) + "', '" +
        id + "', '" + escapeSQL(vehicleModel) +
        "', '" + escapeSQL(vehicleColor) + "');"

        "COMMIT;";

    if (!database.executeQuery(sql)) {
        database.executeQuery("ROLLBACK;");
        return false;
    }

    outVisitorId = id;
    visitorCounter++;

    return true;
}


bool UniversityIdentitySystem::requestOneDayPass(
    const string& visitorId,
    const string& plateNumber,
    const string& validDate,
    string& outPassId
) {
    if (visitorId.empty() || plateNumber.empty() ||
        !VisitorPass::isValidDateFormat(validDate)) {
        return false;
    }

    string id = VisitorPass::formatId(passCounter);

    VisitorPass pass(
        id,
        visitorId,
        plateNumber,
        "ZONE_C",
        validDate
    );

    string sql =
        "INSERT INTO visitor_passes "
        "(pass_id, visitor_id, plate_number, zone_id, "
        "valid_date, approval_status) "
        "VALUES ('" + id + "', '" +
        escapeSQL(visitorId) + "', '" +
        escapeSQL(plateNumber) +
        "', 'ZONE_C', '" +
        escapeSQL(validDate) + "', 'PENDING');";

    if (!database.executeQuery(sql))
        return false;

    outPassId = id;
    passCounter++;

    return true;
}


bool UniversityIdentitySystem::approveOneDayPass(
    const string& adminId,
    const string& passId
) {
    if (adminId.empty() || passId.empty())
        return false;

    string qrPath =
        "generated/qr_codes/" + passId + ".txt";

    ofstream qrFile(qrPath);

    if (!qrFile.is_open())
        return false;

    qrFile << "Visitor Pass ID: " << passId << "\n";
    qrFile << "Approval Status: APPROVED\n";

    qrFile.close();

    string sql =
        "BEGIN TRANSACTION;"

        "UPDATE visitor_passes "
        "SET approval_status = 'APPROVED', "
        "qr_code_path = '" + escapeSQL(qrPath) + "' "
        "WHERE pass_id = '" + escapeSQL(passId) +
        "' AND approval_status = 'PENDING';"

        "INSERT INTO parking_authorizations "
        "(auth_id, plate_number, auth_type, reference_id, is_valid) "
        "SELECT 'AUTH_" + escapeSQL(passId) +
        "', plate_number, 'VISITOR_PASS', pass_id, 1 "
        "FROM visitor_passes "
        "WHERE pass_id = '" + escapeSQL(passId) +
        "' AND approval_status = 'APPROVED' "
        "AND NOT EXISTS ("
        "SELECT 1 FROM parking_authorizations "
        "WHERE reference_id = '" + escapeSQL(passId) +
        "');"

        "COMMIT;";

    if (!database.executeQuery(sql)) {
        database.executeQuery("ROLLBACK;");
        return false;
    }

    return true;
}


bool UniversityIdentitySystem::rejectOneDayPass(
    const string& adminId,
    const string& passId
) {
    if (adminId.empty() || passId.empty())
        return false;

    string sql =
        "UPDATE visitor_passes "
        "SET approval_status = 'REJECTED' "
        "WHERE pass_id = '" + escapeSQL(passId) +
        "' AND approval_status = 'PENDING';";

    return database.executeQuery(sql);
}
