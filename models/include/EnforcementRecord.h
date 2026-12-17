#ifndef ENFORCEMENT_RECORD_H
#define ENFORCEMENT_RECORD_H

#include <string>

// <<abstract>> base class for Violation, Fine and Appeal.
// Every enforcement record has an id and a status, can print itself
// and can turn itself into one CSV line for saving.
class EnforcementRecord {
private:
    std::string id;
    std::string status;

protected:
    void setStatus(const std::string& newStatus);

    // Replaces commas and line breaks so free text is safe inside a CSV line.
    static std::string clean(const std::string& text);

public:
    EnforcementRecord(const std::string& id, const std::string& status);
    virtual ~EnforcementRecord() = default;

    std::string getId() const;
    std::string getStatus() const;

    // Each record type prints and saves itself in its own way (polymorphism).
    virtual void display() const = 0;
    virtual std::string toCsv() const = 0;

    // True if the text is empty or only spaces.
    static bool isBlank(const std::string& text);
};

#endif // ENFORCEMENT_RECORD_H
