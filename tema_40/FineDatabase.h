#pragma once
#ifndef FINEDATABASE_H
#define FINEDATABASE_H

#include <map>
#include <vector>
#include <string>
#include "Violation.h"

class FineDatabase {
private:
    std::map<std::string, std::vector<Violation>> database;
public:
    void addViolation(const std::string& carNumber, const Date& date,
        const std::string& description, double amount);

    void printAll() const;
    void printByCarNumber(const std::string& carNumber) const;

    double getTotalFineSum(const std::string& carNumber) const;

    bool payFine(const std::string& carNumber, size_t violationIndex);

    std::vector<std::pair<std::string, Violation>> searchByDateRange(const Date& start, const Date& end) const;
};

#endif