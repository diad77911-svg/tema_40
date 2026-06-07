#include "FineDatabase.h"
#include <iostream>

int main() {
    FineDatabase db;

    db.addViolation("AA1234BB", Date::fromString("2025-01-10"), "Перевищення швидкості", 340.0);
    db.addViolation("AA1234BB", Date::fromString("2025-02-15"), "Проїзд на червоний", 510.0);
    db.addViolation("BC5678DE", Date::fromString("2024-12-20"), "Неправильне паркування", 255.0);
    db.addViolation("BC5678DE", Date::fromString("2025-03-01"), "Відсутність техогляду", 170.0);

    std::cout << "=== Повна роздруківка бази ===" << std::endl;
    db.printAll();

    std::cout << "=== Роздруківка за номером AA1234BB ===" << std::endl;
    db.printByCarNumber("AA1234BB");

    std::cout << "=== Сумарна сума штрафів для AA1234BB ===" << std::endl;
    double sum = db.getTotalFineSum("AA1234BB");
    std::cout << "Загальна сума: " << sum << " грн" << std::endl << std::endl;

    std::cout << "=== Оплата штрафу (індекс 0) для AA1234BB ===" << std::endl;
    db.payFine("AA1234BB", 0);
    db.printByCarNumber("AA1234BB");

    std::cout << "\n=== Пошук правопорушень за період 2025-01-01 - 2025-02-28 ===" << std::endl;
    auto found = db.searchByDateRange(Date::fromString("2025-01-01"), Date::fromString("2025-02-28"));
    if (found.empty()) {
        std::cout << "Нічого не знайдено." << std::endl;
    }
    else {
        for (const auto& p : found) {
            std::cout << "Авто: " << p.first << ", ";
            p.second.print();
        }
    }

    return 0;
}