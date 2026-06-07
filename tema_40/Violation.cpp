#include "Violation.h"
#include <sstream>
#include <iomanip>

Date::Date(int y, int m, int d) : year(y), month(m), day(d) {}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

bool Date::operator<=(const Date& other) const {
    return (*this < other) || (*this == other);
}

bool Date::operator>=(const Date& other) const {
    return !(*this < other);
}

Date Date::fromString(const std::string& s) {
    int y, m, d;
    char dash1, dash2;
    std::istringstream iss(s);
    iss >> y >> dash1 >> m >> dash2 >> d;
    return Date(y, m, d);
}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << year << "-"
        << std::setw(2) << std::setfill('0') << month << "-"
        << std::setw(2) << std::setfill('0') << day;
    return oss.str();
}

Violation::Violation(const Date& d, const std::string& desc, double amount)
    : date(d), description(desc), fineAmount(amount) {
}

void Violation::print() const {
    std::cout << "  Дата: " << date.toString()
        << ", Опис: " << description
        << ", Сума: " << fineAmount << " грн" << std::endl;
}