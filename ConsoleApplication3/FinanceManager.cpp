#include "FinanceManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <sstream>

// Вычисление, сколько полных дней назад произошла операция
int FinanceManager::getDaysAgo(std::chrono::system_clock::time_point tp) const {
    auto now = std::chrono::system_clock::now();
    auto duration = now - tp;
    return std::chrono::duration_cast<std::chrono::hours>(duration).count() / 24;
}

// Выборка расходов, попадающих под указанный период ("den", "nedelya", "mesyac")
std::vector<Expense> FinanceManager::filterExpenses(const std::string& period) const {
    std::vector<Expense> filtered;
    for (const auto& e : expenses) {
        int days = getDaysAgo(e.date);
        if (period == "den" && days == 0) {
            filtered.push_back(e);
        }
        else if (period == "nedelya" && days < 7) {
            filtered.push_back(e);
        }
        else if (period == "mesyac" && days < 30) {
            filtered.push_back(e);
        }
    }
    return filtered;
}

// Добавление нового кошелька или карты в систему
void FinanceManager::addAccount(const std::string& name, const std::string& account_type) {
    if (accounts.find(name) == accounts.end()) {
        accounts.insert({ name, Account(name, account_type) });
        std::cout << "Счет '" << name << "' (" << account_type << ") успешно создан.\n";
    }
    else {
        std::cout << "Счет с таким названием уже существует.\n";
    }
}

// Пополнение баланса существующего счета
void FinanceManager::depositAccount(const std::string& name, double amount) {
    auto it = accounts.find(name);
    if (it != accounts.end()) {
        if (it->second.deposit(amount)) {
            std::cout << "Счет '" << name << "' пополнен. Текущий баланс: " << it->second.getBalance() << "\n";
        }
    }
    else {
        std::cout << "Счет не найден.\n";
    }
}

// Проведение расходной операции по категории
void FinanceManager::addExpense(const std::string& account_name, double amount, const std::string& category, int days_ago) {
    auto it = accounts.find(account_name);
    if (it != accounts.end()) {
        if (it->second.withdraw(amount)) { // Пытаемся списать деньги
            expenses.push_back(Expense(amount, category, account_name, days_ago));
            std::cout << "Затрата " << amount << " в категории '" << category << "' успешно добавлена.\n";
        }
        else {
            std::cout << "Недостаточно средств на счете.\n";
        }
    }
    else {
        std::cout << "Счет не найден.\n";
    }
}

// Сборка отчета по категориям за определенный период времени
std::string FinanceManager::getReport(const std::string& period) const {
    auto filtered = filterExpenses(period);
    std::stringstream ss;
    ss << "--- Отчет за период: " << period << " ---\n";

    std::map<std::string, double> cat_totals;
    double total = 0;

    // Суммируем расходы по каждой уникальной категории
    for (const auto& e : filtered) {
        cat_totals[e.category] += e.amount;
        total += e.amount;
    }

    for (const auto& pair : cat_totals) {
        ss << "Категория '" << pair.first << "': " << pair.second << "\n";
    }
    ss << "Итого затрат: " << total << "\n";
    return ss.str();
}

// Формирование ТОП-3 максимальных трат и ТОП-3 категорий (для недели и месяца)
std::string FinanceManager::getRatings() const {
    std::stringstream ss;
    ss << "--- РЕЙТИНГИ ---\n";

    std::vector<std::string> periods = { "nedelya", "mesyac" };
    for (const auto& period : periods) {
        auto filtered = filterExpenses(period);
        ss << "\nПериод: " << period << "\n";

        // Сортировка расходов по убыванию суммы для ТОП-3 затрат
        std::sort(filtered.begin(), filtered.end(), [](const Expense& a, const Expense& b) {
            return a.amount > b.amount;
            });

        ss << "  ТОП-3 затрат:\n";
        int count = 0;
        for (const auto& e : filtered) {
            if (count++ >= 3) break;
            ss << "    " << count << ". " << e.amount << " (" << e.category << ")\n";
        }
        if (filtered.empty()) ss << "    Нет данных\n";

        // Группировка по категориям
        std::map<std::string, double> cat_totals;
        for (const auto& e : filtered) {
            cat_totals[e.category] += e.amount;
        }

        // Перенос в вектор для последующей сортировки по значению суммы
        std::vector<std::pair<std::string, double>> cat_vec(cat_totals.begin(), cat_totals.end());
        std::sort(cat_vec.begin(), cat_vec.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
            });

        ss << "  ТОП-3 категорий:\n";
        count = 0;
        for (const auto& pair : cat_vec) {
            if (count++ >= 3) break;
            ss << "    " << count << ". Категория '" << pair.first << "': " << pair.second << "\n";
        }
        if (cat_vec.empty()) ss << "    Нет данных\n";
    }
    return ss.str();
}

// Сохранение всей информации (балансы, отчеты, топы) в текстовый файл
void FinanceManager::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (out.is_open()) {
        out << "=== СИСТЕМА УПРАВЛЕНИЯ ПЕРСОНАЛЬНЫМИ ФИНАНСАМИ ===\n\n";
        out << "СОСТОЯНИЕ СЧЕТОВ:\n";
        for (const auto& pair : accounts) {
            out << "Счет: " << pair.second.getName() << " (" << pair.second.getType()
                << ") | Баланс: " << pair.second.getBalance() << "\n";
        }
        out << "\n";
        out << getReport("den");
        out << getReport("nedelya");
        out << getReport("mesyac");
        out << "\n" << getRatings();
        std::cout << "Отчет успешно сохранен в файл " << filename << "\n";
    }
    else {
        std::cout << "Ошибка открытия файла для записи.\n";
    }
}
