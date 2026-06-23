#include "Expense.h"

Expense::Expense(double amt, const std::string& cat, const std::string& acc_name, int days_ago)
    : amount(amt), category(cat), account_name(acc_name) {

    // Получаем текущую системную дату и время
    auto now = std::chrono::system_clock::now();

    // Если передан параметр дней назад, вычитаем это время из текущего
    if (days_ago > 0) {
        date = now - std::chrono::hours(24 * days_ago);
    }
    else {
        date = now;
    }
}
