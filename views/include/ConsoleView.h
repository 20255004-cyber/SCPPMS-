/**
 * file ConsoleView.h
 * brief Declares the ConsoleView class responsible for rendering the CLI menu,
 *        displaying parking zones, spaces, gate logs, and reading user inputs.
 */

#ifndef CONSOLE_VIEW_H
#define CONSOLE_VIEW_H

#include <string>
#include <vector>
#include "../../models/include/ParkingZone.h"
#include "../../models/include/ParkingSpace.h"
#include "../../models/include/GateEntry.h"

class ConsoleView {
public:
    ConsoleView() = default;
    ~ConsoleView() = default;

    // Main Menu & General Messaging
    void displayHeader() const;
    void displayMainMenu() const;
    void displayMessage(const std::string& message) const;
    void displayError(const std::string& error) const;

    // Data Rendering Methods
    void displayZonesAndSpaces(const std::vector<ParkingZone>& zones) const;
    void displayGateLogs(const std::vector<GateEntry>& logs) const;
    void displayBarrierStatus(bool isOpen) const;

    // Safe Console Input Helpers
    int promptMenuChoice() const;
    std::string promptString(const std::string& promptText) const;
    int promptInt(const std::string& promptText) const;
};

#endif // CONSOLE_VIEW_H