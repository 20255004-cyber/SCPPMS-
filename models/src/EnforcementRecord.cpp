#include "../include/EnforcementRecord.h"

EnforcementRecord::EnforcementRecord(const std::string& id, const std::string& status)
    : id(id), status(status) {}

std::string EnforcementRecord::getId() const { return id; }
std::string EnforcementRecord::getStatus() const { return status; }

void EnforcementRecord::setStatus(const std::string& newStatus) { status = newStatus; }

std::string EnforcementRecord::clean(const std::string& text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        if (result[i] == ',' || result[i] == '\n' || result[i] == '\r') {
            result[i] = ' ';
        }
    }
    return result;
}

bool EnforcementRecord::isBlank(const std::string& text) {
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] != ' ' && text[i] != '\t') {
            return false;
        }
    }
    return true;
}
