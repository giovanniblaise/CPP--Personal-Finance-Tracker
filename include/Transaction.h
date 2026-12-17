#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "Record.h"

class Transaction : public Record {
    private:
        std::string date;
        std::string type; // Income or Expense

    public:
        Transaction(
            double amount,
            const std::string& description,
            const std::string& date,
            const std::string& type,
            const std::string& category
        );
        Transaction(
            int id,
            double amount,
            const std::string& description,
            const std::string& date,
            const std::string& type,
            const std::string& category
        );

        std::string getDate() const;
        void setDate(const std::string& new_date);

        std::string getType() const;
        void setType(const std::string& new_type);
};

#endif