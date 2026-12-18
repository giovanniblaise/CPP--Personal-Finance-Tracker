#include <iostream>
#include <cassert>
#include <cstdio>
#include "Tracker.h"

int main() {
    const std::string filename = "test_backend.db";

    std::remove(filename.c_str());

    int incomeId;
    int foodId;
    int transportId;
    int foodBudgetId;
    int overallBudgetId;
    int billId;

    // TEST 1: Initialize Tracker
    {
        Tracker tracker(filename);

        assert(tracker.getTransactions().empty());
        assert(tracker.getBudgets().empty());
        assert(tracker.getBills().empty());

        std::cout << "PASS: Tracker initialization\n";

        // TEST 2: Add budgets
        MonthlyBudget foodBudget(
            500.0, "Food Budget", "2026-12", 0.0, "Food"
        );

        MonthlyBudget overallBudget(
            1000.0, "Overall Budget", "2026-12", 0.0, "All"
        );

        foodBudgetId = foodBudget.getId();
        overallBudgetId = overallBudget.getId();

        assert(tracker.addBudget(foodBudget));
        assert(tracker.addBudget(overallBudget));
        assert(!tracker.addBudget(foodBudget));

        assert(tracker.getBudgets().size() == 2);

        std::cout << "PASS: Add budgets\n";

        // TEST 3: Add transactions
        Transaction income(
            2000.0, "Salary", "2026-12-01",
            "Income", "Salary"
        );

        Transaction food(
            100.0, "Groceries", "2026-12-05",
            "Expense", "Food"
        );

        Transaction transport(
            50.0, "Gas", "2026-12-10",
            "Expense", "Transportation"
        );

        incomeId = income.getId();
        foodId = food.getId();
        transportId = transport.getId();

        assert(tracker.addTransaction(income));
        assert(tracker.addTransaction(food));
        assert(tracker.addTransaction(transport));
        assert(!tracker.addTransaction(food));

        assert(tracker.getTransactions().size() == 3);

        std::cout << "PASS: Add transactions\n";

        // TEST 4: Financial calculations
        assert(tracker.monthlyIncome("2026-12") == 2000.0);
        assert(tracker.monthlyExpenses("2026-12") == 150.0);
        assert(tracker.monthlyBalance("2026-12") == 1850.0);

        assert(tracker.categorySpending(
            "Food", "2026-12") == 100.0);

        assert(tracker.categorySpending(
            "Transportation", "2026-12") == 50.0);

        assert(tracker.monthlyIncome("2027-01") == 0.0);
        assert(tracker.monthlyExpenses("2027-01") == 0.0);

        std::cout << "PASS: Financial calculations\n";

        // TEST 5: Budget synchronization
        assert(tracker.getBudgets().at(foodBudgetId)
            .getSpent() == 100.0);

        assert(tracker.getBudgets().at(overallBudgetId)
            .getSpent() == 150.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .budgetLeft() == 400.0);

        assert(tracker.getBudgets().at(overallBudgetId)
            .budgetLeft() == 850.0);

        std::cout << "PASS: Budget synchronization\n";

        // TEST 6: Add monthly bill
        MonthlyBill bill(
            80.0, "Internet", 15, "Utilities", false
        );

        billId = bill.getId();

        assert(tracker.addMonthlyBill(bill));
        assert(!tracker.addMonthlyBill(bill));

        assert(tracker.getBills().size() == 1);
        assert(!tracker.getBills().at(billId).isPaid());

        // Bills should not affect expenses
        assert(tracker.monthlyExpenses("2026-12") == 150.0);

        std::cout << "PASS: Add monthly bill\n";

        // TEST 7: Edit transaction
        Transaction updatedFood(
            200.0, "Groceries", "2026-12-05",
            "Expense", "Food"
        );

        assert(tracker.editTransaction(foodId, updatedFood));

        assert(tracker.getTransactions().at(foodId)
            .getId() == foodId);

        assert(tracker.getTransactions().at(foodId)
            .getAmount() == 200.0);

        assert(tracker.monthlyExpenses("2026-12") == 250.0);
        assert(tracker.monthlyBalance("2026-12") == 1750.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .getSpent() == 200.0);

        assert(tracker.getBudgets().at(overallBudgetId)
            .getSpent() == 250.0);

        std::cout << "PASS: Edit transaction\n";

        // TEST 8: Change transaction category
        Transaction updatedTransport(
            50.0, "Restaurant", "2026-12-10",
            "Expense", "Food"
        );

        assert(tracker.editTransaction(
            transportId, updatedTransport));

        assert(tracker.categorySpending(
            "Food", "2026-12") == 250.0);

        assert(tracker.categorySpending(
            "Transportation", "2026-12") == 0.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .getSpent() == 250.0);

        std::cout << "PASS: Transaction category change\n";

        // TEST 9: Change transaction month
        Transaction movedTransaction(
            50.0, "Restaurant", "2027-01-10",
            "Expense", "Food"
        );

        assert(tracker.editTransaction(
            transportId, movedTransaction));

        assert(tracker.monthlyExpenses("2026-12") == 200.0);
        assert(tracker.monthlyExpenses("2027-01") == 50.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .getSpent() == 200.0);

        assert(tracker.getBudgets().at(overallBudgetId)
            .getSpent() == 200.0);

        std::cout << "PASS: Transaction month change\n";

        // TEST 10: Edit budget
        MonthlyBudget updatedBudget(
            600.0, "Updated Food Budget",
            "2026-12", 0.0, "Food"
        );

        assert(tracker.editBudget(foodBudgetId, updatedBudget));

        assert(tracker.getBudgets().at(foodBudgetId)
            .getId() == foodBudgetId);

        assert(tracker.getBudgets().at(foodBudgetId)
            .getAmount() == 600.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .getSpent() == 200.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .budgetLeft() == 400.0);

        std::cout << "PASS: Edit budget\n";

        // TEST 11: Edit monthly bill
        MonthlyBill updatedBill(
            90.0, "Internet", 20, "Utilities", true
        );

        assert(tracker.editMonthlyBill(billId, updatedBill));

        assert(tracker.getBills().at(billId)
            .getId() == billId);

        assert(tracker.getBills().at(billId)
            .getAmount() == 90.0);

        assert(tracker.getBills().at(billId)
            .getDue() == 20);

        assert(tracker.getBills().at(billId).isPaid());

        std::cout << "PASS: Edit monthly bill\n";

        // TEST 12: Nonexistent IDs
        assert(!tracker.deleteTransaction(-1));
        assert(!tracker.deleteBudget(-1));
        assert(!tracker.deleteMonthlyBill(-1));

        assert(!tracker.editTransaction(-1, updatedFood));
        assert(!tracker.editBudget(-1, updatedBudget));
        assert(!tracker.editMonthlyBill(-1, updatedBill));

        std::cout << "PASS: Nonexistent ID handling\n";
    }

    // Tracker and Database are destroyed.
    // Reopen the database with a new Tracker.

    // TEST 13: Verify persistence
    {
        Tracker tracker(filename);

        assert(tracker.getTransactions().size() == 3);
        assert(tracker.getBudgets().size() == 2);
        assert(tracker.getBills().size() == 1);

        assert(tracker.getTransactions().at(foodId)
            .getAmount() == 200.0);

        assert(tracker.getTransactions().at(transportId)
            .getDate() == "2027-01-10");

        assert(tracker.getBudgets().at(foodBudgetId)
            .getAmount() == 600.0);

        assert(tracker.getBills().at(billId).isPaid());

        std::cout << "PASS: Tracker persistence\n";

        // TEST 14: Verify calculations after reopening
        assert(tracker.monthlyIncome("2026-12") == 2000.0);
        assert(tracker.monthlyExpenses("2026-12") == 200.0);
        assert(tracker.monthlyBalance("2026-12") == 1800.0);

        assert(tracker.monthlyExpenses("2027-01") == 50.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .getSpent() == 200.0);

        assert(tracker.getBudgets().at(overallBudgetId)
            .getSpent() == 200.0);

        std::cout << "PASS: Calculations after reopening\n";

        // TEST 15: Delete transaction
        assert(tracker.deleteTransaction(foodId));
        assert(!tracker.deleteTransaction(foodId));

        assert(tracker.getTransactions().size() == 2);

        assert(tracker.monthlyExpenses("2026-12") == 0.0);
        assert(tracker.monthlyBalance("2026-12") == 2000.0);

        assert(tracker.getBudgets().at(foodBudgetId)
            .getSpent() == 0.0);

        assert(tracker.getBudgets().at(overallBudgetId)
            .getSpent() == 0.0);

        std::cout << "PASS: Delete transaction\n";

        // TEST 16: Delete budget
        assert(tracker.deleteBudget(foodBudgetId));
        assert(!tracker.deleteBudget(foodBudgetId));

        assert(tracker.getBudgets().size() == 1);

        std::cout << "PASS: Delete budget\n";

        // TEST 17: Delete monthly bill
        assert(tracker.deleteMonthlyBill(billId));
        assert(!tracker.deleteMonthlyBill(billId));

        assert(tracker.getBills().empty());

        std::cout << "PASS: Delete monthly bill\n";
    }

    // TEST 18: Verify deletions persisted
    {
        Tracker tracker(filename);

        assert(tracker.getTransactions().size() == 2);
        assert(tracker.getBudgets().size() == 1);
        assert(tracker.getBills().empty());

        assert(tracker.getTransactions().count(foodId) == 0);
        assert(tracker.getBudgets().count(foodBudgetId) == 0);

        assert(tracker.getTransactions().count(incomeId) == 1);
        assert(tracker.getTransactions().count(transportId) == 1);
        assert(tracker.getBudgets().count(overallBudgetId) == 1);

        assert(tracker.monthlyExpenses("2026-12") == 0.0);
        assert(tracker.monthlyExpenses("2027-01") == 50.0);

        std::cout << "PASS: Deletions persisted\n";
    }

    // Clean up test database
    std::remove(filename.c_str());

    std::cout << "\nALL BACKEND TESTS PASSED!\n";

    return 0;
}