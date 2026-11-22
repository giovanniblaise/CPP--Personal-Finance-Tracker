#ifndef MONTHLYBILL_H
#define MONTHLYBILL_H

#include "Record.h"

class MonthlyBill : public Record {
    private:
        int dayDue;
        std::string category;
        bool paid;
    
    public:
        MonthlyBill(
            double amount,
            const std::string& description,
            int dayDue,
            const std::string& category,
            bool paid = false
        );

        int getDue() const;
        void setDue(int new_day);

        std::string getCategory() const;
        void setCategory(const std::string& new_category);

        bool isPaid() const;
        void setPaid (bool new_status);
};

#endif