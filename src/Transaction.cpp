#include "Transaction.h"

Transaction::Transaction(
    double amount,
    const std::string& description,
    const std::string& date,
    const std::string& type,
    const std::string& category
): Record(amount, description), date(date), type(type == "Income" || type == "Expense" ? type : "NULL"), category(category) {}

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

std::string Transaction::getCategory() const {
    return category;
}

void Transaction::setCategory(const std::string& new_category) {
    category = new_category;
}