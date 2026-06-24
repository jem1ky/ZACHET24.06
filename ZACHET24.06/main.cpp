#include <iostream>
#include <Windows.h>

#include "FinanceManager.h"

// Основная программа
int main() {
    // Устанавливаем UTF-8 кодовую страницу для консоли
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    FinanceManager manager;

    // Добавляем несколько счетов
    manager.addAccount(Account("Кошелек", "wallet", 1000.0));
    manager.addAccount(Account("Дебетовая карта", "debit_card", 5000.0));
    manager.addAccount(Account("Кредитная карта", "credit_card", 30000.0));

    // Добавляем расходы
    manager.addExpense("Кошелек", Transaction("2026-06-24", 150.0, Category("Еда"), "Обед"));
    manager.addExpense("Дебетовая карта", Transaction("2026-06-24", 700.0, Category("Транспорт"), "Такси"));
    manager.addExpense("Кошелек", Transaction("2026-06-23", 250.0, Category("Развлечения"), "Кино"));
    manager.addExpense("Дебетовая карта", Transaction("2026-06-20", 1200.0, Category("Покупки"), "Одежда"));

    // Печать счетов
    manager.printAllAccounts();

    // Отчёт за период
    manager.printReportByPeriod("2026-06-20", "2026-06-24");

    // ТОП-3 затрат и категорий за месяц
    manager.printTopExpensesByPeriod("month:2026-06");
    manager.printTopCategoriesByPeriod("month:2026-06");

    // Сохранение в файл
    manager.saveReportToFile("report.txt");

    return 0;
}