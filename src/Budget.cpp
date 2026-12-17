#include "Budget.h"

MonthlyBudget::MonthlyBudget(
    double amount,
    const std::string& description,
    const std::string& month,
    double total_spent,
    const std::string& category
): Record(amount, description, category), month(month), total_spent(total_spent) {}

MonthlyBudget::MonthlyBudget(
    int id,
    double amount,
    const std::string& description,
    const std::string& month,
    double total_spent,
    const std::string& category
): Record(id, amount, description, category), month(month), total_spent(total_spent) {}

std::string MonthlyBudget::getMonth() const {
    return month;
}

void MonthlyBudget::setMonth(const std::string& new_month) {
    month = new_month;
}

double MonthlyBudget::getSpent() const {
    return total_spent;
}

void MonthlyBudget::setSpent(double new_expense) {
    total_spent = new_expense;
}
        
double MonthlyBudget::budgetLeft() const {
    return amount - total_spent;
}