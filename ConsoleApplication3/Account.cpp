#include "Account.h"

// Конструктор: устанавливает имя, тип и нулевой начальный баланс
Account::Account(const std::string& name, const std::string& account_type)
    : name(name), account_type(account_type), balance(0.0) {
}

// Пополнение баланса (сумма должна быть строго больше нуля)
bool Account::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        return true;
    }
    return false;
}

// Списание баланса (проверяет наличие достаточного количества средств)
bool Account::withdraw(double amount) {
    if (amount > 0 && balance >= amount) {
        balance -= amount;
        return true;
    }
    return false;
}

std::string Account::getName() const { return name; }
std::string Account::getType() const { return account_type; }
double Account::getBalance() const { return balance; }
