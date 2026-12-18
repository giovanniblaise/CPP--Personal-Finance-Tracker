#ifndef TRACKER_H
#define TRACKER_H

#include <unordered_map>
#include "Budget.h"
#include "MonthlyBill.h"
#include "Transaction.h"
#include "Database.h"

class Tracker {
    private:
        Database database;

        std::unordered_map<int, MonthlyBudget> budgets;
        std::unordered_map<int, MonthlyBill> bills;
        std::unordered_map<int, Transaction> transactions;

        void synchronizeBudgets(); 
    
    public:
        explicit Tracker(const std::string& file);

        bool addBudget(const MonthlyBudget& new_budget);
        bool deleteBudget(int id);
        bool editBudget(int id, const MonthlyBudget& new_budget);
        void printBudgets() const;
        const std::unordered_map<int, MonthlyBudget>& getBudgets() const;
        
        bool addMonthlyBill(const MonthlyBill& new_bill);
        bool deleteMonthlyBill(int id);
        bool editMonthlyBill(int id, const MonthlyBill& new_bill);
        void printBills() const;
        const std::unordered_map<int, MonthlyBill>& getBills() const;

        bool addTransaction(const Transaction& new_transaction);
        bool deleteTransaction (int id);
        bool editTransaction(int id, const Transaction& new_transaction);
        void printTransactions() const;
        const std::unordered_map<int, Transaction>& getTransactions() const;

        double monthlyIncome(const std::string& month) const;
        double monthlyExpenses(const std::string& month) const;
        double monthlyBalance(const std::string& month) const;
        double categorySpending(const std::string& category, const std::string& month) const;  
};

#endif