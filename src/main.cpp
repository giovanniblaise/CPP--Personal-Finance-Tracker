#include "Database.h"
#include <iostream>

int main() {
    Transaction t1(50, 25.50, "Lunch",
                   "2026-12-17", "Expense", "Food");

    MonthlyBudget b1(100, 500.00, "Food Budget",
                     "2026-12", 0.0, "Food");

    MonthlyBill m1(25, 100.00, "Internet",
                   15, "Utilities", false);

    Transaction t2(35.00, "Dinner",
                   "2026-12-18", "Expense", "Food");

    std::cout << t1.getId() << std::endl;
    std::cout << b1.getId() << std::endl;
    std::cout << m1.getId() << std::endl;
    std::cout << t2.getId() << std::endl;

    return 0;
}