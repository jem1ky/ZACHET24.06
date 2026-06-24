#include "Account.h"

// Конструктор по умолчанию
Account::Account() : name("Unnamed"), type("wallet"), balance(0.0) {}

// Конструктор с параметрами
Account::Account(const std::string& name, const std::string& type, double balance)
    : name(name), type(type), balance(balance) {}

std::string Account::getName() const {
    return name;
}

std::string Account::getType() const {
    return type;
}

double Account::getBalance() const {
    return balance;
}

// Пополнение счёта
void Account::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

// Списание с учётом наличия средств
bool Account::spend(double amount, const Transaction& transaction) {
    if (amount > 0 && balance >= amount) {
        balance -= amount;
        history.push_back(transaction);
        return true;
    }
    return false;
}

// Добавление операции в историю
void Account::addTransaction(const Transaction& transaction) {
    history.push_back(transaction);
}

const std::vector<Transaction>& Account::getHistory() const {
    return history;
}