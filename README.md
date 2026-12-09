# Campus Parking System

Starter directory structure for the campus parking system. Model, controller, and view files are placeholders ready for implementation. SQLite and QR code libraries are not bundled; add the upstream library files under `libs/` when needed. The Android app directories are reserved for Phase 5.

## Build

Compile `main.cpp` with a C++ compiler (for example, `g++ -std=c++17 main.cpp -o campus-parking`).





/////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////

SCPPMS/
├── .gitignore
├── README.md
├── main.cpp
├── CampusParking.exe
├── sqlite3.o
│
├── controllers/
│   ├── include/
│   │   ├── DatabaseManager.h
│   │   ├── ParkingSensorSystem.h
│   │   ├── PaymentGateway.h
│   │   ├── SecurityOfficer.h
│   │   └── UniversityIdentitySystem.h
│   └── src/
│       ├── DatabaseManager.cpp
│       ├── ParkingSensorSystem.cpp
│       ├── PaymentGateway.cpp
│       ├── SecurityOfficer.cpp
│       └── UniversityIdentitySystem.cpp
│
├── models/
│   ├── include/
│   │   ├── Fine.h
│   │   ├── GateEntry.h
│   │   ├── ParkingAuthorization.h
│   │   ├── ParkingSpace.h
│   │   ├── ParkingZone.h
│   │   ├── Permit.h
│   │   ├── StaffMember.h
│   │   ├── Student.h
│   │   ├── User.h
│   │   ├── Vehicle.h
│   │   ├── Violation.h
│   │   ├── Visitor.h
│   │   └── VisitorPass.h
│   └── src/
│       ├── Fine.cpp
│       ├── GateEntry.cpp
│       ├── ParkingAuthorization.cpp
│       ├── ParkingSpace.cpp
│       ├── ParkingZone.cpp
│       ├── Permit.cpp
│       ├── StaffMember.cpp
│       ├── Student.cpp
│       ├── User.cpp
│       ├── Vehicle.cpp
│       ├── Violation.cpp
│       ├── Visitor.cpp
│       └── VisitorPass.cpp
│
├── views/
│   ├── include/
│   │   └── ConsoleView.h
│   └── src/
│       └── ConsoleView.cpp
│
├── database/
│   ├── .gitkeep
│   ├── schema.sql
│   └── CampusParking.db
│
├── generated/
│   └── qr_codes/
│       └── .gitkeep
│
└── libs/
    ├── qrcode/
    │   └── README.md
    └── sqlite/
        ├── README.md
        ├── sqlite3.c
        └── sqlite3.h
```[cite: 1]