#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include "Category.h"

// Класс операции расхода/пополнения
class Transaction {
private:
    std::string date;   // Дата в формате YYYY-MM-DD
    double amount;      // Сумма
    Category category;  // Категория
    std::string description; // Описание

public:
    Transaction();
    Transaction(const std::string& date, double amount, const Category& category, const std::string& description);

    std::string getDate() const;
    double getAmount() const;
    Category getCategory() const;
    std::string getDescription() const;
};

#endif