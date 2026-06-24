#include "Transaction.h"

// Конструктор по умолчанию
Transaction::Transaction() : date("1970-01-01"), amount(0.0), category(Category("Unknown")), description("") {}

// Конструктор с параметрами
Transaction::Transaction(const std::string& date, double amount, const Category& category, const std::string& description)
    : date(date), amount(amount), category(category), description(description) {}

std::string Transaction::getDate() const {
    return date;
}

double Transaction::getAmount() const {
    return amount;
}

Category Transaction::getCategory() const {
    return category;
}

std::string Transaction::getDescription() const {
    return description;
}