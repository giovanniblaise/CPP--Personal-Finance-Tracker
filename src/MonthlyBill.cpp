#include "MonthlyBill.h"

MonthlyBill::MonthlyBill(
            double amount,
            const std::string& description,
            int dayDue,
            const std::string& category,
            bool paid
        ) : Record(amount, description, category), dayDue(dayDue >= 1 && dayDue <= 31 ? dayDue : 1), paid(paid) {}

MonthlyBill::MonthlyBill(
            int id,
            double amount,
            const std::string& description,
            int dayDue,
            const std::string& category,
            bool paid
        ) : Record(id, amount, description, category), dayDue(dayDue >= 1 && dayDue <= 31 ? dayDue : 1), paid(paid) {}

int MonthlyBill::getDue() const {
    return dayDue;
}

void MonthlyBill::setDue(int new_day) {
    if (new_day >= 1 && new_day <= 31) {
        dayDue = new_day;
    }
}

bool MonthlyBill::isPaid() const {
    return paid;
}
        
void MonthlyBill::setPaid (bool new_status) {
    paid = new_status;
}