#include <iostream>
#include "Tracker.h"

Tracker::Tracker(const std::string& file) : database(file) {
    std::vector<Transaction> vecTransactions = database.loadTransactions();
    std::vector<MonthlyBudget> vecBudgets = database.loadBudgets();
    std::vector<MonthlyBill> vecBills = database.loadBills();

    for (const auto& t : vecTransactions) {
        transactions.emplace(t.getId(), t);
    }

    for (const auto& b : vecBudgets) {
        budgets.emplace(b.getId(), b);
    }

    for (const auto& b : vecBills) {
        bills.emplace(b.getId(), b);
    }

    synchronizeBudgets();
}

bool Tracker::addBudget(const MonthlyBudget& new_budget) {
    int id = new_budget.getId();

    if (budgets.find(id) != budgets.end()) {
        return false;
    }

    if (!(database.insertBudget(new_budget))) {
        return false;
    }

    budgets.emplace(id, new_budget);

    synchronizeBudgets();

    return true;
}

bool Tracker::deleteBudget(int id) {
    auto result = budgets.find(id);

    if (result == budgets.end()) {
        return false;
    }

    if (!(database.deleteBudget(id))) {
        return false;
    }

    budgets.erase(result);

    return true;
}

bool Tracker::editBudget(int id, const MonthlyBudget& new_budget) {
    auto result = budgets.find(id);
    
    if (result == budgets.end()) {
        return false;
    }

    if (!(database.editBudget(id, new_budget))) {
        return false;
    }

    result->second.setAmount(new_budget.getAmount());
    result->second.setDescription(new_budget.getDescription());
    result->second.setMonth(new_budget.getMonth());
    result->second.setCategory(new_budget.getCategory());

    synchronizeBudgets();
    
    return true;
}

void Tracker::printBudgets() const {
    for (const auto& b : budgets) {
        std::cout << "Id: " << b.first << ", " << 
        "Amount: " << b.second.getAmount() << ", " <<
        "Description: " << b.second.getDescription() << ", " <<
        "Month: " << b.second.getMonth() << ", " <<
        "Spent: " << b.second.getSpent() << ", " <<
        "Category: " << b.second.getCategory() << std::endl;  
    }
}

const std::unordered_map<int, MonthlyBudget>& Tracker::getBudgets() const {
    return budgets;
}

bool Tracker::addMonthlyBill(const MonthlyBill& new_bill) {
    int id = new_bill.getId();

    if (bills.find(id) != bills.end()) {
        return false;
    }

    if (!(database.insertBill(new_bill))) {
        return false;
    }

    bills.emplace(id, new_bill);

    return true;
}

bool Tracker::deleteMonthlyBill(int id) {
    auto result = bills.find(id);

    if (result == bills.end()) {
        return false;
    }

    if (!(database.deleteBill(id))) {
        return false;
    }

    bills.erase(result);

    return true;
}

bool Tracker::editMonthlyBill(int id, const MonthlyBill& new_bill) {
    auto result = bills.find(id);
    
    if (result == bills.end()) {
        return false;
    }

    if (!(database.editBill(id, new_bill))) {
        return false;
    }

    result->second.setAmount(new_bill.getAmount());
    result->second.setDescription(new_bill.getDescription());
    result->second.setCategory(new_bill.getCategory());
    result->second.setDue(new_bill.getDue());
    result->second.setPaid(new_bill.isPaid());
    
    return true;
}

void Tracker::printBills() const {
    for (const auto& b : bills) {
        std::cout << "Id: " << b.first << ", " << 
        "Amount: " << b.second.getAmount() << ", " <<
        "Description: " << b.second.getDescription() << ", " <<
        "Category: " << b.second.getCategory() << ", " <<
        "Due: " << b.second.getDue() << ", " <<
        "Paid: " << b.second.isPaid() <<  std::endl;  
    }
}

const std::unordered_map<int, MonthlyBill>& Tracker::getBills() const {
    return bills;
}

bool Tracker::addTransaction(const Transaction& new_transaction) {
    int id = new_transaction.getId();

    if (transactions.find(id) != transactions.end()) {
        return false;
    }

    if (!(database.insertTransaction(new_transaction))) {
        return false;
    }

    transactions.emplace(id, new_transaction);

    synchronizeBudgets();

    return true;
}

bool Tracker::deleteTransaction(int id) {
    auto result = transactions.find(id);

    if (result == transactions.end()) {
        return false;
    }

    if (!(database.deleteTransaction(id))) {
        return false;
    }

    transactions.erase(result);

    synchronizeBudgets();

    return true;
}

bool Tracker::editTransaction(int id, const Transaction& new_transaction) {
    auto result = transactions.find(id);
    
    if (result == transactions.end()) {
        return false;
    }

    if (!(database.editTransaction(id, new_transaction))) {
        return false;
    }

    result->second.setAmount(new_transaction.getAmount());
    result->second.setDescription(new_transaction.getDescription());
    result->second.setCategory(new_transaction.getCategory());
    result->second.setDate(new_transaction.getDate());
    result->second.setType(new_transaction.getType());

    synchronizeBudgets();
    
    return true;
}

void Tracker::printTransactions() const {
    for (const auto& t : transactions) {
        std::cout << "Id: " << t.first << ", " << 
        "Amount: " << t.second.getAmount() << ", " <<
        "Description: " << t.second.getDescription() << ", " <<
        "Category: " << t.second.getCategory() << ", " <<
        "Date: " << t.second.getDate() << ", " <<
        "Type: " << t.second.getType() <<  std::endl;  
    }
}

const std::unordered_map<int, Transaction>& Tracker::getTransactions() const {
    return transactions;
}


double Tracker::monthlyIncome(const std::string& month) const {
    double total = 0;

    for (const auto& t: transactions) {
        if (t.second.getDate().substr(0,7) == month && t.second.getType() == "Income") {
            total += t.second.getAmount();
        }
    }

    return total;
}

double Tracker::monthlyExpenses(const std::string& month) const {
    double total = 0;

    for (const auto& t: transactions) {
        if (t.second.getDate().substr(0,7) == month && t.second.getType() == "Expense") {
            total += t.second.getAmount();
        }
    }

    return total;
}

double Tracker::monthlyBalance(const std::string& month) const {
    return monthlyIncome(month) - monthlyExpenses(month);
}

double Tracker::categorySpending(const std::string& category, const std::string& month) const {
    double total = 0;

    for (const auto& t: transactions) {
        if (t.second.getCategory() == category &&
            t.second.getDate().substr(0,7) == month && 
        t.second.getType() == "Expense") {
            total += t.second.getAmount();
        }
    }

    return total;
}

void Tracker::synchronizeBudgets() {
    for (auto& b: budgets) {
        std::string month = b.second.getMonth();
        std::string category = b.second.getCategory();

        if (category == "All") {
            b.second.setSpent(monthlyExpenses(month));
        }
        else {
            b.second.setSpent(categorySpending(category, month));
        }  
    }
}