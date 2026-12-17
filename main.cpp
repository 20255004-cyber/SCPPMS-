#include <iostream>
#include <string>

#include "controllers/include/DatabaseManager.h"
#include "controllers/include/ParkingSensorSystem.h"
#include "views/include/ConsoleView.h"

using namespace std;

int main() {

    DatabaseManager database;

    if (!database.connect()) {
        cerr << "Failed to connect to database." << endl;
        return 1;
    }

    if (!database.initializeSchema()) {
        cerr << "Failed to initialize database schema." << endl;
        return 1;
    }

    ParkingSensorSystem sensor(&database);

    if (!sensor.initialize()) {
        cerr << "Failed to initialize parking sensor system." << endl;
        return 1;
    }

    ConsoleView view;

    view.displayHeader();

    bool running = true;

    while (running) {

        view.displayMainMenu();

        int choice = view.promptMenuChoice();

        switch (choice) {

        case 1:
            sensor.runSyncCycle();
            view.displayZonesAndSpaces(sensor.getCachedZones());
            break;

        case 2: {
            string plate = view.promptString("Enter vehicle plate number: ");
            string gate = view.promptString("Enter gate name: ");

            sensor.processVehicleEntry(plate, gate);
            view.displayBarrierStatus(sensor.isBarrierOpen());
            break;
        }

        case 3: {
            string plate = view.promptString("Enter vehicle plate number: ");
            string space = view.promptString("Enter parking space ID: ");

            sensor.processVehicleExit(plate, space);
            view.displayBarrierStatus(sensor.isBarrierOpen());
            break;
        }

        case 4: {
            string space = view.promptString("Enter parking space ID: ");
            int status = view.promptInt("Enter 1 if occupied, 0 if available: ");

            if (status == 0 || status == 1) {
                sensor.updateSensorReading(space, status == 1);
                view.displayMessage("Sensor update submitted.");
            } else {
                view.displayError("Invalid sensor status.");
            }
            break;
        }

        case 5:
            sensor.runSyncCycle();
            view.displayMessage("Sensor synchronization completed.");
            break;

        case 6:
            view.displayGateLogs(database.getRecentGateEntries());
            break;

        case 0:
            running = false;
            view.displayMessage("Thank you for using SCPPMS.");
            break;

        default:
            view.displayError("Invalid menu choice. Try again.");
        }
    }

    database.disconnect();

    return 0;
}
