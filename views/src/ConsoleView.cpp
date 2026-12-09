/**
 * file ConsoleView.cpp
 * brief Implements the ConsoleView class methods for terminal output formatting
 *        and validated user input handling in SCPPMS.
 */

#include "../include/ConsoleView.h"
#include <iostream>
#include <limits>

using namespace std;

// Displays the system banner at startup
void ConsoleView::displayHeader() const {
    cout << "\n==============================================================" << endl;
    cout << "   SMART CAMPUS PARKING & PERMIT MANAGEMENT SYSTEM (SCPPMS)   " << endl;
    cout << "==============================================================\n" << endl;
}

// Renders the interactive CLI options
void ConsoleView::displayMainMenu() const {
    cout << "================ SCPPMS GATE & SENSOR CONSOLE ================" << endl;
    cout << "1. View Live Parking Zones & Spaces" << endl;
    cout << "2. Simulate Vehicle Entry at Gate" << endl;
    cout << "3. Simulate Vehicle Exit at Gate" << endl;
    cout << "4. Simulate Individual Space Sensor Update" << endl;
    cout << "5. Run 30-Second Sensor Sync Cycle" << endl;
    cout << "6. View Recent Gate Entry/Exit Logs" << endl;
    cout << "0. Exit Program" << endl;
    cout << "==============================================================" << endl;
}

// Prints a standard informational message
void ConsoleView::displayMessage(const string& message) const {
    cout << message << endl;
}

// Prints a formatted error message
void ConsoleView::displayError(const string& error) const {
    cerr << "[Error] " << error << endl;
}

// Displays all parking zones and their individual spaces
void ConsoleView::displayZonesAndSpaces(const vector<ParkingZone>& zones) const {
    cout << "\n==================== CAMPUS PARKING STATUS ====================" << endl;
    if (zones.empty()) {
        cout << "No parking zones configured in the database." << endl;
    } else {
        for (const auto& zone : zones) {
            cout << "[" << zone.getZoneId() << "] " << zone.getZoneName()
                 << " | Allowed: " << zone.getAllowedRole()
                 << " | Available: " << zone.getAvailableSpaces() << "/" << zone.getTotalCapacity() << endl;

            for (const auto& space : zone.getSpaces()) {
                cout << "    -> " << space.getSpaceNumber() << " (" << space.getSpaceId() << ") : "
                     << ParkingSpace::statusToString(space.getStatus()) << endl;
            }
        }
    }
    cout << "===============================================================\n" << endl;
}

// Displays recent gate entry/exit records
void ConsoleView::displayGateLogs(const vector<GateEntry>& logs) const {
    cout << "\n==================== RECENT GATE LOGS ====================\n";
    if (logs.empty()) {
        cout << "No gate logs recorded yet." << endl;
    } else {
        for (const auto& entry : logs) {
            cout << "#" << entry.getEntryId()
                 << " | Plate: " << entry.getPlateNumber()
                 << " | Gate: " << entry.getGateName()
                 << " | Status: " << (entry.isAccessGranted() ? "GRANTED" : "DENIED")
                 << " | In: " << entry.getEntryTime()
                 << " | Out: " << (entry.hasExited() ? entry.getExitTime() : "Inside");
            if (!entry.getDenialReason().empty()) {
                cout << " | Reason: " << entry.getDenialReason();
            }
            cout << endl;
        }
    }
    cout << "==========================================================\n" << endl;
}

// Displays the current physical state of the gate barrier
void ConsoleView::displayBarrierStatus(bool isOpen) const {
    cout << "Barrier State: " << (isOpen ? "OPEN" : "CLOSED") << "\n" << endl;
}

// Prompts for and validates a numeric menu selection
int ConsoleView::promptMenuChoice() const {
    int choice = -1;
    cout << "Select an option: ";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

// Prompts for a line of text input
string ConsoleView::promptString(const string& promptText) const {
    string input;
    cout << promptText;
    getline(cin, input);
    return input;
}

// Prompts for and validates an integer input
int ConsoleView::promptInt(const string& promptText) const {
    int value = -1;
    cout << promptText;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}