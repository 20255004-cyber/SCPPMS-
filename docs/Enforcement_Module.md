# Enforcement module: violations, fines and appeals

Part of SCPPMS Phase 3. It covers FR7 and FR8 and the use cases UC-09 (View Fine Details),
UC-10 (Pay Fine), UC-11 (Submit Fine Appeal) and UC-12 (Report Violation).

## Files

| File | What it does |
|---|---|
| `models/include/EnforcementRecord.h`, `models/src/EnforcementRecord.cpp` | Abstract base class for the three records: id, status, `display()`, `toCsv()` |
| `models/include/Violation.h`, `models/src/Violation.cpp` | A violation recorded by an officer: `record()`, `notifyOwner()` |
| `models/include/Fine.h`, `models/src/Fine.cpp` | A fine and its status: `pay()`, `submitAppeal()`, overdue check, receipt |
| `models/include/Appeal.h`, `models/src/Appeal.cpp` | An appeal against a fine: `submit()`, `review()` |
| `controllers/include/SecurityOfficer.h`, `controllers/src/SecurityOfficer.cpp` | Inherits `User`. Controller for violations, fines and appeals, plus saving and loading |
| `tests/test_enforcement.cpp` | Unit tests for AT-09, AT-10, AT-11 and the alternative flows |
| `tests/doctest.h` | The doctest unit-test framework (one header file, MIT license) |
| `demo/enforcement_demo.cpp` | Demo program used for manual testing |

## OOP principles

- **Encapsulation:** all data is private. It only changes through functions that check the rules, for example `Fine::pay()` only works when the fine is UNPAID or OVERDUE.
- **Inheritance:** `SecurityOfficer` inherits `User`. `Violation`, `Fine` and `Appeal` inherit `EnforcementRecord`.
- **Polymorphism:** `SecurityOfficer` overrides `User::displayInfo()`. Each record overrides `display()` and `toCsv()`, and `saveToFiles()` calls `toCsv()` through an `EnforcementRecord` reference.
- **Abstraction:** `EnforcementRecord` is an abstract class (pure virtual `display()` and `toCsv()`). The controller hides the steps behind simple calls such as `payFine()` and `submitAppeal()`.

## Fine status (State Diagram 2, Phase 2)

- RECORDED → owner notified → UNPAID → paid online → PAID
- UNPAID → due date passes → OVERDUE → paid with a 50 EGP late fee → PAID
- UNPAID → appeal sent → UNDER_REVIEW → accepted → CANCELLED, or rejected → UNPAID

A fine is due 14 days after the violation. Amounts: No Permit 300, Expired Permit 200,
Wrong Zone 150, Blocking Fire Hydrant 500, any other type 100 (EGP).

## Data management

`saveToFiles()` and `loadFromFiles()` write and read `database/violations.csv`,
`database/fines.csv` and `database/appeals.csv`.

## Build and run (from the project folder)

Unit tests:

```
g++ -std=c++17 -Imodels/include tests/test_enforcement.cpp models/src/EnforcementRecord.cpp models/src/Violation.cpp models/src/Fine.cpp models/src/Appeal.cpp models/src/User.cpp models/src/Vehicle.cpp controllers/src/SecurityOfficer.cpp -o test_enforcement
./test_enforcement
```

Demo: use the same command with `demo/enforcement_demo.cpp` instead of
`tests/test_enforcement.cpp` and `-o enforcement_demo`, then run `./enforcement_demo`.
On Windows, run `test_enforcement.exe` and `enforcement_demo.exe`.

## Manual testing (demo program)

| Test | Steps | Expected | Actual | Result |
|---|---|---|---|---|
| AT-09 | Officer records "No Permit" for ABC 1234 in Zone A with a photo | Violation saved with date and time; owner notified | VIO-0001 saved at 2026-12-17 10:30; message in the owner's inbox; fine FIN-0001 (300 EGP) is UNPAID | Pass |
| AT-10 | Pay FIN-0001 with card 4111 1111 1111 1111 | Fine marked as paid; receipt given | FIN-0001 is PAID with receipt RCPT-0001 | Pass |
| AT-10, UC-10 A1 | Pay with a card ending in 0000 | Payment declined; fine stays unpaid | "The payment was declined. The fine is still unpaid." | Pass |
| AT-11 | Send an appeal for FIN-0002 with a reason | Appeal saved as under review; admin can see it | APL-0001 is UNDER_REVIEW and listed for the admin | Pass |
| Review appeal | Admin accepts APL-0001 | Fine cancelled | FIN-0002 is CANCELLED | Pass |
| Overdue fine | Check fines on 2027-01-05 | Unpaid fine becomes overdue with the late fee | FIN-0003 is OVERDUE, 250 EGP | Pass |

## Automated testing

`tests/test_enforcement.cpp` has 13 test cases (85 checks), all passing:
AT-09, AT-10 and AT-11 from Section 10, the alternative flows UC-10 A1/A3, UC-11 A1/A2
and UC-12 A1/A2, appeal review, overdue fines, UC-09 access to own fines only,
polymorphism through a `User` pointer, `verifyAuthorization()`, and saving and loading the CSV files.
