#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>
#include <chrono>

// Структура для хранения данных об одной расходной операции
struct Expense {
    double amount;               // Сумма затраты
    std::string category;        // Категория ("Produkty", "Transport" и т.д.)
    std::string account_name;    // Название счета, с которого ушли деньги
    std::chrono::system_clock::time_point date; // Время совершения операции

    // Конструктор с параметром смещения дней назад (для симуляции дат)
    Expense(double amt, const std::string& cat, const std::string& acc_name, int days_ago = 0);
};

#endif
