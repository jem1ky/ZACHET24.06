#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include "Transaction.h"

// Класс счета: кошелек или карта
class Account {
private:
    std::string name;                 // Название счета
    std::string type;                 // Тип: wallet / debit_card / credit_card
    double balance;                   // Баланс
    std::vector<Transaction> history; // История операций

public:
    Account();
    Account(const std::string& name, const std::string& type, double balance = 0.0);

    std::string getName() const;
    std::string getType() const;
    double getBalance() const;

    void deposit(double amount);                 // Пополнение
    bool spend(double amount, const Transaction& transaction); // Списание
    void addTransaction(const Transaction& transaction);       // Добавить операцию

    const std::vector<Transaction>& getHistory() const;
};

#endif