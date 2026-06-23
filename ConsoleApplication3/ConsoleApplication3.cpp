#include "FinanceManager.h"
#include <iostream>

int main() {
    // Включение поддержки UTF-8 вывода в консоли Windows для корректного отображения русского языка
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    FinanceManager manager;

    // 1. Создание кошельков и карт (строки в кавычках изменены на латиницу)
    manager.addAccount("Osnovnaya_karta", "debetovaya");
    manager.addAccount("Kreditka_Sber", "kreditnaya");
    manager.addAccount("Nalichnye", "koshelek");

    std::cout << "\n";

    // 2. Пополнение счетов
    manager.depositAccount("Osnovnaya_karta", 50000);
    manager.depositAccount("Kreditka_Sber", 10000);
    manager.depositAccount("Nalichnye", 5000);

    std::cout << "\n";

    // 3. Внесение тестовых затрат
    // 4-й параметр — это количество дней назад (0 - сегодня, 3 - три дня назад и т.д.)
    manager.addExpense("Osnovnaya_karta", 1500, "Produkty", 0);
    manager.addExpense("Osnovnaya_karta", 500, "Transport", 0);
    manager.addExpense("Nalichnye", 3000, "Razvlecheniya", 3);
    manager.addExpense("Kreditka_Sber", 4500, "Odejda", 5);
    manager.addExpense("Osnovnaya_karta", 12000, "Kommunalka", 10);

    // 4. Вывод отчетов в консоль за разные периоды
    std::cout << "\n" << manager.getReport("den");
    std::cout << "\n" << manager.getReport("nedelya");
    std::cout << "\n" << manager.getReport("mesyac");

    // 5. Вывод рейтингов ТОП-3
    std::cout << "\n" << manager.getRatings();

    // 6. Экспорт всех данных в текстовый файл
    manager.saveToFile();

    return 0;
}
