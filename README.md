# Campus Parking System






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
│   │   ├── Payment.h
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
│       ├── Payment.cpp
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
