-- Campus Parking System database schema
-- TODO: Add tables and constraints.
-- ============================================================================
-- File: database/schema.sql
-- Description: Defines the SQLite relational database schema for the Smart
--              Campus Parking & Permit Management System (SCPPMS), including
--              tables, constraints, foreign keys, and initial seed data.
-- ============================================================================

-- Enable foreign key constraints in SQLite
PRAGMA foreign_keys = ON;

-- 1. Base Users Table
CREATE TABLE IF NOT EXISTS users (
    user_id TEXT PRIMARY KEY,
    full_name TEXT NOT NULL,
    email TEXT UNIQUE NOT NULL,
    phone TEXT,
    password_hash TEXT NOT NULL,
    role TEXT NOT NULL CHECK(role IN ('STUDENT', 'STAFF', 'VISITOR', 'SECURITY', 'ADMIN')),
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP
);

-- 2. Students Table (Inherits from User)
CREATE TABLE IF NOT EXISTS students (
    user_id TEXT PRIMARY KEY,
    student_university_id TEXT UNIQUE NOT NULL,
    faculty TEXT NOT NULL,
    academic_year INTEGER,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- 3. Staff Members Table (Inherits from User)
CREATE TABLE IF NOT EXISTS staff_members (
    user_id TEXT PRIMARY KEY,
    staff_university_id TEXT UNIQUE NOT NULL,
    department TEXT NOT NULL,
    position TEXT,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- 4. Visitors Table (Inherits from User)
CREATE TABLE IF NOT EXISTS visitors (
    user_id TEXT PRIMARY KEY,
    national_id TEXT UNIQUE NOT NULL,
    visit_purpose TEXT NOT NULL,
    host_staff_id TEXT,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE SET NULL,
    FOREIGN KEY (host_staff_id) REFERENCES staff_members(user_id) ON DELETE SET NULL
);

-- 5. Vehicles Table
CREATE TABLE IF NOT EXISTS vehicles (
    plate_number TEXT PRIMARY KEY,
    owner_id TEXT NOT NULL,
    model TEXT NOT NULL,
    color TEXT NOT NULL,
    vehicle_type TEXT DEFAULT 'CAR',
    FOREIGN KEY (owner_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- 6. Parking Zones Table
CREATE TABLE IF NOT EXISTS parking_zones (
    zone_id TEXT PRIMARY KEY,
    zone_name TEXT NOT NULL,
    allowed_role TEXT NOT NULL CHECK(allowed_role IN ('STUDENT', 'STAFF', 'VISITOR', 'ALL')),
    total_capacity INTEGER NOT NULL,
    available_spaces INTEGER NOT NULL
);

-- 7. Individual Parking Spaces Table
CREATE TABLE IF NOT EXISTS parking_spaces (
    space_id TEXT PRIMARY KEY,
    zone_id TEXT NOT NULL,
    space_number TEXT NOT NULL,
    status TEXT NOT NULL DEFAULT 'AVAILABLE' CHECK(status IN ('AVAILABLE', 'OCCUPIED', 'RESERVED', 'MAINTENANCE')),
    sensor_id TEXT UNIQUE,
    last_updated DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (zone_id) REFERENCES parking_zones(zone_id) ON DELETE CASCADE
);

-- 8. Recurring/Seasonal Permits Table
CREATE TABLE IF NOT EXISTS permits (
    permit_id TEXT PRIMARY KEY,
    user_id TEXT NOT NULL,
    plate_number TEXT NOT NULL,
    zone_id TEXT NOT NULL,
    issue_date DATETIME DEFAULT CURRENT_TIMESTAMP,
    expiry_date DATETIME NOT NULL,
    status TEXT NOT NULL DEFAULT 'PENDING' CHECK(status IN ('PENDING', 'ACTIVE', 'EXPIRED', 'REVOKED')),
    qr_code_path TEXT,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    FOREIGN KEY (plate_number) REFERENCES vehicles(plate_number) ON DELETE CASCADE,
    FOREIGN KEY (zone_id) REFERENCES parking_zones(zone_id) ON DELETE CASCADE
);

-- 9. Temporary Visitor Passes Table
CREATE TABLE IF NOT EXISTS visitor_passes (
    pass_id TEXT PRIMARY KEY,
    visitor_id TEXT NOT NULL,
    plate_number TEXT NOT NULL,
    zone_id TEXT NOT NULL,
    valid_date DATE NOT NULL,
    approval_status TEXT NOT NULL DEFAULT 'PENDING' CHECK(approval_status IN ('PENDING', 'APPROVED', 'REJECTED', 'USED')),
    qr_code_path TEXT,
    FOREIGN KEY (visitor_id) REFERENCES visitors(user_id) ON DELETE CASCADE,
    FOREIGN KEY (plate_number) REFERENCES vehicles(plate_number) ON DELETE CASCADE,
    FOREIGN KEY (zone_id) REFERENCES parking_zones(zone_id) ON DELETE CASCADE
);

-- 10. Unified Parking Authorizations Table
CREATE TABLE IF NOT EXISTS parking_authorizations (
    auth_id TEXT PRIMARY KEY,
    plate_number TEXT NOT NULL,
    auth_type TEXT NOT NULL CHECK(auth_type IN ('PERMIT', 'VISITOR_PASS')),
    reference_id TEXT NOT NULL, -- References either permit_id or pass_id
    is_valid INTEGER NOT NULL DEFAULT 1,
    FOREIGN KEY (plate_number) REFERENCES vehicles(plate_number) ON DELETE CASCADE
);

-- 11. Gate Entry & Exit Logs Table
CREATE TABLE IF NOT EXISTS gate_entries (
    entry_id INTEGER PRIMARY KEY AUTOINCREMENT,
    plate_number TEXT NOT NULL,
    gate_name TEXT NOT NULL,
    entry_time DATETIME DEFAULT CURRENT_TIMESTAMP,
    exit_time DATETIME,
    access_granted INTEGER NOT NULL CHECK(access_granted IN (0, 1)),
    denial_reason TEXT
);

-- 12. Payments Table
CREATE TABLE IF NOT EXISTS payments (
    payment_id TEXT PRIMARY KEY,
    user_id TEXT NOT NULL,
    reference_type TEXT NOT NULL CHECK(reference_type IN ('PERMIT', 'FINE')),
    reference_id TEXT NOT NULL,
    amount REAL NOT NULL,
    payment_date DATETIME DEFAULT CURRENT_TIMESTAMP,
    status TEXT NOT NULL DEFAULT 'COMPLETED' CHECK(status IN ('PENDING', 'COMPLETED', 'FAILED')),
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- 13. Violations Table
CREATE TABLE IF NOT EXISTS violations (
    violation_id TEXT PRIMARY KEY,
    plate_number TEXT NOT NULL,
    zone_id TEXT,
    violation_type TEXT NOT NULL,
    description TEXT,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (zone_id) REFERENCES parking_zones(zone_id) ON DELETE SET NULL
);

-- 14. Fines and Appeals Table
CREATE TABLE IF NOT EXISTS fines (
    fine_id TEXT PRIMARY KEY,
    violation_id TEXT UNIQUE NOT NULL,
    amount REAL NOT NULL,
    status TEXT NOT NULL DEFAULT 'UNPAID' CHECK(status IN ('UNPAID', 'PAID', 'APPEALED', 'WAIVED')),
    appeal_reason TEXT,
    due_date DATETIME,
    FOREIGN KEY (violation_id) REFERENCES violations(violation_id) ON DELETE CASCADE
);

-- ============================================================================
-- Seed Data: Initial Zones and Spaces for Testing
-- ============================================================================

INSERT OR IGNORE INTO parking_zones (zone_id, zone_name, allowed_role, total_capacity, available_spaces) VALUES
('ZONE_A', 'Student Main Parking', 'STUDENT', 50, 50),
('ZONE_B', 'Faculty & Staff Parking', 'STAFF', 30, 30),
('ZONE_C', 'Visitors Gate Parking', 'VISITOR', 20, 20);

INSERT OR IGNORE INTO parking_spaces (space_id, zone_id, space_number, status, sensor_id) VALUES
('SP_A01', 'ZONE_A', 'A-01', 'AVAILABLE', 'SENS_A01'),
('SP_A02', 'ZONE_A', 'A-02', 'AVAILABLE', 'SENS_A02'),
('SP_A03', 'ZONE_A', 'A-03', 'AVAILABLE', 'SENS_A03'),
('SP_B01', 'ZONE_B', 'B-01', 'AVAILABLE', 'SENS_B01'),
('SP_B02', 'ZONE_B', 'B-02', 'AVAILABLE', 'SENS_B02'),
('SP_C01', 'ZONE_C', 'C-01', 'AVAILABLE', 'SENS_C01');