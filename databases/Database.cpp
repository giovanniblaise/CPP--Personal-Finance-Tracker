#include "Database.h"
#include <stdexcept>

Database::Database(const std::string& file) {
    int result = sqlite3_open(file.c_str(), &db);

    if (result != SQLITE_OK) {
        std::string message;
        if (db != nullptr) {
            message = sqlite3_errmsg(db);
            sqlite3_close(db);
        }
        else {
            message = "Connection failed.";
        }

        throw std::runtime_error(message);
    }

    try {
        buildTables();
    }
    catch (...) {
        sqlite3_close(db);
        throw;
    }
}

Database::~Database() {
    if (db != nullptr) {
        sqlite3_close(db);
    }
}

void Database::buildTables() {
    const char* sql_statement = R"(
        CREATE TABLE IF NOT EXISTS transactions (
            id INTEGER PRIMARY KEY,
            amount REAL NOT NULL,
            description TEXT NOT NULL,
            category TEXT NOT NULL,
            date TEXT NOT NULL,
            type TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS budgets (
            id INTEGER PRIMARY KEY,
            amount REAL NOT NULL,
            description TEXT NOT NULL,
            category TEXT NOT NULL,
            month TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS bills (
            id INTEGER PRIMARY KEY,
            amount REAL NOT NULL,
            description TEXT NOT NULL,
            category TEXT NOT NULL,
            day_due INTEGER NOT NULL,
            paid INTEGER NOT NULL
        );
    )";

    char* error_message = nullptr;

    int result = sqlite3_exec(db, sql_statement, nullptr, nullptr, &error_message);

    if (result != SQLITE_OK) {
        std::string error;
        if (error_message != nullptr) {
            error = error_message;
            sqlite3_free(error_message);
        }
        else {
            error = "Failed to build tables.";
        }
         
        throw std::runtime_error(error);
    }
}

bool Database::insertTransaction(const Transaction& new_transaction) {
    const char* sql_statement = R"(
        INSERT INTO transactions
            (id, amount, description, category, date, type)
        VALUES (?, ?, ?, ?, ?, ?);
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (
        sqlite3_bind_int(stmt, 1, new_transaction.getId()) != SQLITE_OK ||
        sqlite3_bind_double(stmt, 2, new_transaction.getAmount()) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, new_transaction.getDescription().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 4, new_transaction.getCategory().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 5, new_transaction.getDate().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 6, new_transaction.getType().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {

        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE;
}

bool Database::editTransaction(int id, const Transaction& new_transaction) {
    const char* sql_statement = R"(
        UPDATE transactions
        SET amount = ?, 
            description = ?,
            category = ?, 
            date = ?, 
            type = ?
        WHERE id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (
        sqlite3_bind_double(stmt, 1, new_transaction.getAmount()) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, new_transaction.getDescription().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, new_transaction.getCategory().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 4, new_transaction.getDate().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 5, new_transaction.getType().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 6, id) != SQLITE_OK) {

        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE && sqlite3_changes(db) > 0;
}

bool Database::deleteTransaction(int id) {
        const char* sql_statement = R"(
        DELETE
        FROM transactions
        WHERE id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (sqlite3_bind_int(stmt, 1, id) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE && sqlite3_changes(db) > 0;
}


bool Database::insertBudget(const MonthlyBudget& new_budget) {
    const char* sql_statement = R"(
        INSERT INTO budgets
            (id, amount, description, category, month)
        VALUES (?, ?, ?, ?, ?);
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (
        sqlite3_bind_int(stmt, 1, new_budget.getId()) != SQLITE_OK ||
        sqlite3_bind_double(stmt, 2, new_budget.getAmount()) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, new_budget.getDescription().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 4, new_budget.getCategory().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 5, new_budget.getMonth().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK) {

        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE;
}

bool Database::editBudget(int id, const MonthlyBudget& new_budget) {
    const char* sql_statement = R"(
        UPDATE budgets
        SET amount = ?, 
            description = ?,
            category = ?, 
            month = ?
        WHERE id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (
        sqlite3_bind_double(stmt, 1, new_budget.getAmount()) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, new_budget.getDescription().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, new_budget.getCategory().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 4, new_budget.getMonth().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 5, id) != SQLITE_OK) {

        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE && sqlite3_changes(db) > 0;
}

bool Database::deleteBudget(int id) {
        const char* sql_statement = R"(
        DELETE
        FROM budgets
        WHERE id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (sqlite3_bind_int(stmt, 1, id) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE && sqlite3_changes(db) > 0;
}


bool Database::insertBill(const MonthlyBill& new_bill) {
    const char* sql_statement = R"(
        INSERT INTO bills
            (id, amount, description, category, day_due, paid)
        VALUES (?, ?, ?, ?, ?, ?);
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (
        sqlite3_bind_int(stmt, 1, new_bill.getId()) != SQLITE_OK ||
        sqlite3_bind_double(stmt, 2, new_bill.getAmount()) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, new_bill.getDescription().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 4, new_bill.getCategory().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 5, new_bill.getDue()) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 6, new_bill.isPaid()) != SQLITE_OK) {

        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE;
}

bool Database::editBill(int id, const MonthlyBill& new_bill) {
    const char* sql_statement = R"(
        UPDATE bills
        SET amount = ?, 
            description = ?,
            category = ?, 
            day_due = ?, 
            paid = ?
        WHERE id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (
        sqlite3_bind_double(stmt, 1, new_bill.getAmount()) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, new_bill.getDescription().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, new_bill.getCategory().c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 4, new_bill.getDue()) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 5, new_bill.isPaid()) != SQLITE_OK ||
        sqlite3_bind_int(stmt, 6, id) != SQLITE_OK) {

        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE && sqlite3_changes(db) > 0;
}

bool Database::deleteBill(int id) {
        const char* sql_statement = R"(
        DELETE
        FROM bills
        WHERE id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        return false;
    }

    if (sqlite3_bind_int(stmt, 1, id) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return false;   
    }

    result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return result == SQLITE_DONE && sqlite3_changes(db) > 0;
}

std::vector<Transaction> Database::loadTransactions() {
    std::vector<Transaction> transactions;

    const char* sql_statement = R"(
        SELECT *
        FROM transactions;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        std::string message = sqlite3_errmsg(db);
        throw std::runtime_error(message);
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);

        double amount = sqlite3_column_double(stmt, 1);

        std::string description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));

        std::string category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        std::string date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));

        std::string type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));

        Transaction transaction(id, amount, description, date, type, category);
        transactions.push_back(transaction);
    }

    if (result != SQLITE_DONE) {
        std::string message = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(message);
    }

    sqlite3_finalize(stmt);

    return transactions;
}

std::vector<MonthlyBudget> Database::loadBudgets() {
    std::vector<MonthlyBudget> budgets;

    const char* sql_statement = R"(
        SELECT *
        FROM budgets;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        std::string message = sqlite3_errmsg(db);
        throw std::runtime_error(message);
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);

        double amount = sqlite3_column_double(stmt, 1);

        std::string description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));

        std::string category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        std::string month = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));

        MonthlyBudget budget(id, amount, description, month, 0.0, category);
        budgets.push_back(budget);
    }

    if (result != SQLITE_DONE) {
        std::string message = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(message);
    }

    sqlite3_finalize(stmt);

    return budgets;
}

std::vector<MonthlyBill> Database::loadBills() {
    std::vector<MonthlyBill> bills;

    const char* sql_statement = R"(
        SELECT *
        FROM bills;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr);

    if (result != SQLITE_OK) {
        std::string message = sqlite3_errmsg(db);
        throw std::runtime_error(message);
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);

        double amount = sqlite3_column_double(stmt, 1);

        std::string description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));

        std::string category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        int day_due = sqlite3_column_int(stmt, 4);

        bool paid = sqlite3_column_int(stmt, 5) != 0;

        MonthlyBill bill(id, amount, description, day_due, category, paid);
        bills.push_back(bill);
    }

    if (result != SQLITE_DONE) {
        std::string message = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error(message);
    }

    sqlite3_finalize(stmt);

    return bills;
}