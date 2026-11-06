#include "Record.h"

int Record::nextId = 1;

Record::Record(double amount) : id(nextId++), amount(amount) {}

double Record::getAmount() const {
    return amount;
}

void Record::setAmount(double new_amount) {
    amount = new_amount;
}

int Record::getId() const {
    return id;
}