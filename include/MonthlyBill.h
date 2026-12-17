#ifndef MONTHLYBILL_H
#define MONTHLYBILL_H

#include "Record.h"

class MonthlyBill : public Record {
    private:
        int dayDue;
        bool paid;
    
    public:
        MonthlyBill(
            double amount,
            const std::string& description,
            int dayDue,
            const std::string& category,
            bool paid = false
        );
        MonthlyBill(
            int id,
            double amount,
            const std::string& description,
            int dayDue,
            const std::string& category,
            bool paid = false
        );

        int getDue() const;
        void setDue(int new_day);

        bool isPaid() const;
        void setPaid (bool new_status);
};

#endif