#ifndef VIOLATION_H
#define VIOLATION_H

#include <string>
#include <iostream>

struct Date {
    int year, month, day;

    Date(int y = 0, int m = 0, int d = 0);

    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;   
    bool operator<=(const Date& other) const;
    bool operator>=(const Date& other) const;

    static Date fromString(const std::string& s);
    std::string toString() const;
};

struct Violation {
    Date date;
    std::string description;
    double fineAmount;

    Violation(const Date& d, const std::string& desc, double amount);
    void print() const;
};

#endif