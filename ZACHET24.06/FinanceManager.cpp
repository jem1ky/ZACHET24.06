#include "FinanceManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>

// Добавить счёт
void FinanceManager::addAccount(const Account& account) {
    accounts.push_back(account);
}

// Пополнение счёта по индексу
void FinanceManager::depositToAccount(int index, double amount) {
    if (index >= 0 && index < (int)accounts.size()) {
        accounts[index].deposit(amount);
    }
}

// Добавить расход
void FinanceManager::addExpense(const std::string& accountName, const Transaction& expense) {
    expenses.push_back(expense);

    for (auto& acc : accounts) {
        if (acc.getName() == accountName) {
            acc.spend(expense.getAmount(), expense);
            break;
        }
    }
}

// Показать все счета
void FinanceManager::printAllAccounts() const {
    std::cout << "=== Счета ===\n";
    for (size_t i = 0; i < accounts.size(); ++i) {
        std::cout << i + 1 << ". " << accounts[i].getName()
            << " | Тип: " << accounts[i].getType()
            << " | Баланс: " << accounts[i].getBalance() << "\n";
    }
}

// Проверка попадания в период
bool FinanceManager::isDateInPeriod(const std::string& date, const std::string& period) const {
    // Для простоты используем формат периода: day:YYYY-MM-DD, week:YYYY-MM, month:YYYY-MM
    if (period.size() >= 5 && period.rfind("day:", 0) == 0) {
        return date == period.substr(4);
    }
    if (period.size() >= 6 && period.rfind("week:", 0) == 0) {
        return date.rfind(period.substr(5), 0) == 0;
    }
    if (period.size() >= 7 && period.rfind("month:", 0) == 0) {
        return date.rfind(period.substr(6), 0) == 0;
    }
    return false;
}

// Проверка диапазона дат
bool FinanceManager::isDateBetween(const std::string& date, const std::string& from, const std::string& to) const {
    return date >= from && date <= to;
}

// Отчёт по периоду
void FinanceManager::printReportByPeriod(const std::string& from, const std::string& to) const {
    std::map<std::string, double> categorySums;
    double total = 0.0;

    for (const auto& e : expenses) {
        if (isDateBetween(e.getDate(), from, to)) {
            total += e.getAmount();
            categorySums[e.getCategory().getName()] += e.getAmount();
        }
    }

    std::cout << "\n=== Отчёт за период " << from << " - " << to << " ===\n";
    std::cout << "Всего расходов: " << total << "\n";
    std::cout << "По категориям:\n";
    for (const auto& p : categorySums) {
        std::cout << " - " << p.first << ": " << p.second << "\n";
    }
}

// Топ-3 по расходам
void FinanceManager::printTopExpensesByPeriod(const std::string& period) const {
    std::map<std::string, double> sums;

    for (const auto& e : expenses) {
        if (isDateInPeriod(e.getDate(), period)) {
            sums[e.getDescription()] += e.getAmount();
        }
    }

    printTopList(sums, "ТОП-3 затрат");
}

// Топ-3 категорий
void FinanceManager::printTopCategoriesByPeriod(const std::string& period) const {
    std::map<std::string, double> sums;

    for (const auto& e : expenses) {
        if (isDateInPeriod(e.getDate(), period)) {
            sums[e.getCategory().getName()] += e.getAmount();
        }
    }

    printTopList(sums, "ТОП-3 категорий");
}

// Общая функция вывода топа
void FinanceManager::printTopList(const std::map<std::string, double>& data, const std::string& title) const {
    std::vector<std::pair<std::string, double>> vec(data.begin(), data.end());

    std::sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
        });

    std::cout << "\n=== " << title << " ===\n";
    for (size_t i = 0; i < vec.size() && i < 3; ++i) {
        std::cout << i + 1 << ". " << vec[i].first << " -> " << vec[i].second << "\n";
    }
}

// Сохранение отчёта в файл
void FinanceManager::saveReportToFile(const std::string& filename) const {
    std::ofstream file(filename);

    if (!file) {
        std::cout << "Не удалось открыть файл для записи.\n";
        return;
    }

    file << "Отчёт по счетам и расходам\n";
    file << "Счета:\n";
    for (const auto& acc : accounts) {
        file << acc.getName() << " | " << acc.getType() << " | " << acc.getBalance() << "\n";
    }

    file << "\nРасходы:\n";
    for (const auto& e : expenses) {
        file << e.getDate() << " | " << e.getAmount() << " | "
            << e.getCategory().getName() << " | " << e.getDescription() << "\n";
    }

    file.close();
}