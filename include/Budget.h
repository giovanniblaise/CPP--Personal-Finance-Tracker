#ifndef BUDGET_H
#define BUDGET_H

#include "Record.h"

class MonthlyBudget : public Record {
    private:
        std::string month;
        double total_spent;
    
    public:
        MonthlyBudget(
            double amount,
            const std::string& description,
            const std::string& month,
            double total_spent
        );

        std::string getMonth() const;
        void setMonth(const std::string& new_month);

        double getSpent() const;
        void setSpent(double new_expense);
        void updateSpent(double new_expense);
        
        double budgetLeft() const;
};

#endif