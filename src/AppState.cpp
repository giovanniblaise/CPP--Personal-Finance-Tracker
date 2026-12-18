#include "AppState.h"

namespace {
Tracker tracker;
Database* database = nullptr;
}

namespace AppState {
Tracker& GetTracker() {
    return tracker;
}

Database* GetDatabase() {
    return database;
}

void Initialize(Database& databaseRef) {
    database = &databaseRef;

    for (const Transaction& transaction : database->getTransactions()) {
        tracker.addTransaction(transaction);
    }
    for (const MonthlyBudget& budget : database->getBudgets()) {
        tracker.addBudget(budget);
    }
    for (const MonthlyBill& bill : database->getBills()) {
        tracker.addMonthlyBill(bill);
    }
}
}
