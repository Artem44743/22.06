#ifndef FINANCEMANAGER_H
#define FINANCEMANAGER_H

#include <vector>
#include <map>
#include "Account.h"
#include "Expense.h"

// Центральный класс системы для управления всеми счетами и затратами
class FinanceManager {
private:
    std::map<std::string, Account> accounts; // Список счетов (поиск по имени)
    std::vector<Expense> expenses;           // Общий массив всех расходов

    // Вспомогательные методы для фильтрации данных
    std::vector<Expense> filterExpenses(const std::string& period) const;
    int getDaysAgo(std::chrono::system_clock::time_point tp) const;

public:
    // Основные операции пользователя
    void addAccount(const std::string& name, const std::string& account_type = "debetovaya");
    void depositAccount(const std::string& name, double amount);
    void addExpense(const std::string& account_name, double amount, const std::string& category, int days_ago = 0);

    // Генерация отчетов и работа с файлами
    std::string getReport(const std::string& period) const;
    std::string getRatings() const;
    void saveToFile(const std::string& filename = "finance_report.txt") const;
};

#endif
