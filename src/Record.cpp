#include "Record.h"

int Record::nextId = 1;

Record::Record(double amount, const std::string& description) : id(nextId++), amount(amount), description(description) {}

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