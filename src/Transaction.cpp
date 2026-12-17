#include "Transaction.h"

Transaction::Transaction(
    double amount,
    const std::string& description,
    const std::string& date,
    const std::string& type,
    const std::string& category
): Record(amount, description, category), date(date), type(type == "Income" || type == "Expense" ? type : "NULL") {}

Transaction::Transaction(
    int id,
    double amount,
    const std::string& description,
    const std::string& date,
    const std::string& type,
    const std::string& category
): Record(id, amount, description, category), date(date), type(type == "Income" || type == "Expense" ? type : "NULL") {}

std::string Transaction::getDate() const {
    return date;
}

void Transaction::setDate(const std::string& new_date) {
    date = new_date;
}

std::string Transaction::getType() const {
    return type;
}

void Transaction::setType(const std::string& new_type) {
    if (new_type == "Income" || new_type == "Expense") {
        type = new_type;
    }
}