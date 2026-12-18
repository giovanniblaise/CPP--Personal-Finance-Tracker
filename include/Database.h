#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <string>
#include <vector>
#include "Budget.h"
#include "MonthlyBill.h"
#include "Transaction.h"

class Database {
    private:
        sqlite3* db = nullptr;
        void buildTables();
    
    public:
        explicit Database(const std::string& file);
        ~Database();

        Database(const Database&) = delete;
        Database& operator=(const Database&) = delete;

        bool insertBudget(const MonthlyBudget& new_budget);
        bool editBudget(int id, const MonthlyBudget& new_budget);
        bool deleteBudget(int id);

        bool insertBill(const MonthlyBill& new_bill);
        bool editBill(int id, const MonthlyBill& new_bill);
        bool deleteBill(int id);
        
        bool insertTransaction(const Transaction& new_transaction);
        bool editTransaction(int id, const Transaction& new_transaction);
        bool deleteTransaction(int id);

        std::vector<MonthlyBudget> getBudgets() const;
        std::vector<MonthlyBill> getBills() const;
        std::vector<Transaction> getTransactions() const;
};

#endif