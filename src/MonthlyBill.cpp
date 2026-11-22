#include "MonthlyBill.h"

MonthlyBill::MonthlyBill(
            double amount,
            const std::string& description,
            int dayDue,
            const std::string& category,
            bool paid
        ) : Record(amount, description), dayDue(dayDue >= 1 && dayDue <= 31 ? dayDue : 1), category(category), paid(paid) {}

int MonthlyBill::getDue() const {
    return dayDue;
}

void MonthlyBill::setDue(int new_day) {
    if (new_day >= 1 && new_day <= 31) {
        dayDue = new_day;
    }
}

std::string MonthlyBill::getCategory() const {
    return category;
}

void MonthlyBill::setCategory(const std::string& new_category) {
    category = new_category;
}

bool MonthlyBill::isPaid() const {
    return paid;
}
        
void MonthlyBill::setPaid (bool new_status) {
    paid = new_status;
}