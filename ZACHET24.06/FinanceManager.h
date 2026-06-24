#ifndef FINANCEMANAGER_H
#define FINANCEMANAGER_H

#include <vector>
#include <map>
#include <string>
#include "Account.h"

// Класс управления личными финансами
class FinanceManager {
private:
    std::vector<Account> accounts;        // Все кошельки и карты
    std::vector<Transaction> expenses;    // Все затраты

public:
    void addAccount(const Account& account); // Добавить счёт
    void depositToAccount(int index, double amount); // Пополнение счёта
    void addExpense(const std::string& accountName, const Transaction& expense); // Добавить расход

    void printAllAccounts() const;
    void printReportByPeriod(const std::string& from, const std::string& to) const;

    void printTopExpensesByPeriod(const std::string& period) const;
    void printTopCategoriesByPeriod(const std::string& period) const;

    void saveReportToFile(const std::string& filename) const;

private:
    bool isDateInPeriod(const std::string& date, const std::string& period) const;
    bool isDateBetween(const std::string& date, const std::string& from, const std::string& to) const;
    void printTopList(const std::map<std::string, double>& data, const std::string& title) const;
};

#endif