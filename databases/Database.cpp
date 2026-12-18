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

std::vector<MonthlyBudget> Database::getBudgets() const {
    std::vector<MonthlyBudget> budgets;
    const char* sql_statement =
        "SELECT id, amount, description, category, month FROM budgets;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr) != SQLITE_OK) {
        return budgets;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* description =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        const char* category =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        const char* month =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        budgets.emplace_back(
            sqlite3_column_int(stmt, 0),
            sqlite3_column_double(stmt, 1),
            description ? description : "",
            month ? month : "",
            0.0,
            category ? category : ""
        );
    }

    sqlite3_finalize(stmt);
    return budgets;
}

std::vector<MonthlyBill> Database::getBills() const {
    std::vector<MonthlyBill> bills;
    const char* sql_statement =
        "SELECT id, amount, description, category, day_due, paid FROM bills;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr) != SQLITE_OK) {
        return bills;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* description =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        const char* category =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        bills.emplace_back(
            sqlite3_column_int(stmt, 0),
            sqlite3_column_double(stmt, 1),
            description ? description : "",
            sqlite3_column_int(stmt, 4),
            category ? category : "",
            sqlite3_column_int(stmt, 5) != 0
        );
    }

    sqlite3_finalize(stmt);
    return bills;
}

std::vector<Transaction> Database::getTransactions() const {
    std::vector<Transaction> transactions;
    const char* sql_statement =
        "SELECT id, amount, description, category, date, type FROM transactions;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql_statement, -1, &stmt, nullptr) != SQLITE_OK) {
        return transactions;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* description =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        const char* category =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        const char* date =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        const char* type =
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        transactions.emplace_back(
            sqlite3_column_int(stmt, 0),
            sqlite3_column_double(stmt, 1),
            description ? description : "",
            date ? date : "",
            type ? type : "",
            category ? category : ""
        );
    }

    sqlite3_finalize(stmt);
    return transactions;
}