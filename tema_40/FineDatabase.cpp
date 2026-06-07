#include "FineDatabase.h"
#include <iostream>

void FineDatabase::addViolation(const std::string& carNumber, const Date& date,
    const std::string& description, double amount) {
    Violation v(date, description, amount);
    database[carNumber].push_back(v);
}

void FineDatabase::printAll() const {
    if (database.empty()) {
        std::cout << "База даних порожня." << std::endl;
        return;
    }
    for (const auto& entry : database) {
        std::cout << "Автомобіль: " << entry.first << std::endl;
        if (entry.second.empty()) {
            std::cout << "  Немає правопорушень." << std::endl;
        }
        else {
            for (const auto& violation : entry.second) {
                violation.print();
            }
        }
        std::cout << std::endl;
    }
}

void FineDatabase::printByCarNumber(const std::string& carNumber) const {
    auto it = database.find(carNumber);
    if (it == database.end()) {
        std::cout << "Автомобіль з номером " << carNumber << " не знайдено." << std::endl;
        return;
    }
    std::cout << "Правопорушення для " << carNumber << ":" << std::endl;
    if (it->second.empty()) {
        std::cout << "  Немає правопорушень." << std::endl;
    }
    else {
        for (size_t i = 0; i < it->second.size(); ++i) {
            std::cout << "  [" << i << "] ";
            it->second[i].print();
        }
    }
}

double FineDatabase::getTotalFineSum(const std::string& carNumber) const {
    auto it = database.find(carNumber);
    if (it == database.end()) {
        std::cout << "Автомобіль з номером " << carNumber << " не знайдено." << std::endl;
        return 0.0;
    }
    double sum = 0.0;
    for (const auto& v : it->second) {
        sum += v.fineAmount;
    }
    return sum;
}

bool FineDatabase::payFine(const std::string& carNumber, size_t violationIndex) {
    auto it = database.find(carNumber);
    if (it == database.end()) {
        std::cout << "Автомобіль з номером " << carNumber << " не знайдено." << std::endl;
        return false;
    }
    if (violationIndex >= it->second.size()) {
        std::cout << "Неправильний індекс правопорушення." << std::endl;
        return false;
    }
    it->second.erase(it->second.begin() + violationIndex);
    std::cout << "Штраф сплачено (видалено з бази)." << std::endl;
    return true;
}

std::vector<std::pair<std::string, Violation>> FineDatabase::searchByDateRange(const Date& start, const Date& end) const {
    std::vector<std::pair<std::string, Violation>> result;
    for (const auto& entry : database) {
        for (const auto& v : entry.second) {
            if (start <= v.date && v.date <= end) {
                result.emplace_back(entry.first, v);
            }
        }
    }
    return result;
}