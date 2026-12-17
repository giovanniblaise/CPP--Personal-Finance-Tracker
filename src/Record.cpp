#include "Record.h"

int Record::nextId = 1;

Record::Record(double amount, const std::string& description, const std::string& category) : id(nextId++), amount(amount), description(description), category(category) {}

Record::Record(int id, double amount, const std::string& description, const std::string& category) : id(id), amount(amount), description(description), category(category) {
    if (id >= nextId) {
        nextId = id + 1;
    }
}

int Record::getId() const {
    return id;
}

double Record::getAmount() const {
    return amount;
}

void Record::setAmount(double new_amount) {
    amount = new_amount;
}

std::string Record::getDescription() const {
    return description;
}

void Record::setDescription(const std::string& new_description) {
    description = new_description;
}

std::string Record::getCategory() const {
    return category;
}

void Record::setCategory(const std::string& new_category) {
    category = new_category;
}