#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

// Класс для представления отдельного финансового счета или карты
class Account {
private:
    std::string name;          // Имя счета (например, "Osnovnaya_karta")
    std::string account_type;   // Тип ("debetovaya", "kreditnaya", "koshelek")
    double balance;            // Текущий баланс

public:
    // Конструктор для инициализации счета
    Account(const std::string& name, const std::string& account_type);

    bool deposit(double amount);  // Метод пополнения счета
    bool withdraw(double amount); // Метод списания со счета

    // Геттеры для получения данных
    std::string getName() const;
    std::string getType() const;
    double getBalance() const;
};

#endif
