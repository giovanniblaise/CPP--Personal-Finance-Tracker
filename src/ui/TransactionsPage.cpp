#include "TransactionsPage.h"
#include "Tracker.h"
#include "AppState.h"
#include "Transaction.h"
#include "imgui.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {
Tracker& tracker = AppState::GetTracker();

char monthFilter[8] = "2026-12";
char addDescription[128] = "";
char addDate[11] = "2026-12-17";
char addCategory[64] = "";
double addAmount = 0.0;
int addType = 1;

char editDescription[128] = "";
char editDate[11] = "";
char editCategory[64] = "";
double editAmount = 0.0;
int editType = 1;
int editingId = -1;
char statusText[128] = "";

bool IsValidDate(const char* value) {
    if (std::strlen(value) != 10 ||
        value[4] != '-' || value[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) continue;
        if (value[i] < '0' || value[i] > '9') return false;
    }

    int year = (value[0]-'0')*1000 + (value[1]-'0')*100 +
               (value[2]-'0')*10 + (value[3]-'0');
    int month = (value[5]-'0')*10 + (value[6]-'0');
    int day = (value[8]-'0')*10 + (value[9]-'0');
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;

    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    int daysInMonth[] = {31, leap ? 29 : 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};
    return day <= daysInMonth[month - 1];
}

bool IsValidMonth(const char* value) {
    return std::strlen(value) == 7 && value[4] == '-' &&
           value[0] >= '0' && value[0] <= '9' &&
           value[1] >= '0' && value[1] <= '9' &&
           value[2] >= '0' && value[2] <= '9' &&
           value[3] >= '0' && value[3] <= '9' &&
           value[5] >= '0' && value[5] <= '9' &&
           value[6] >= '0' && value[6] <= '9';
}

std::string CurrentDate() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    if (!local) return "2026-01-01";

    char date[11];
    std::strftime(date, sizeof(date), "%Y-%m-%d", local);
    return std::string(date);
}

void InitializeDates() {
    static bool initialized = false;
    if (initialized) return;
    initialized = true;

    std::string date = CurrentDate();
    std::snprintf(monthFilter, sizeof(monthFilter), "%.7s", date.c_str());
    std::snprintf(addDate, sizeof(addDate), "%s", date.c_str());
}
}

void ShowTransactionsPage() {
    InitializeDates();

    const char* types[] = {"Income", "Expense"};
    bool monthOnly = IsValidMonth(monthFilter);
    std::string selectedMonth(monthFilter);

    double income = monthOnly ? tracker.monthlyIncome(selectedMonth) : 0.0;
    double expenses = monthOnly ? tracker.monthlyExpenses(selectedMonth) : 0.0;
    double balance = monthOnly ? tracker.monthlyBalance(selectedMonth) : 0.0;

    ImGui::Text("Transactions");
    ImGui::Separator();

    ImGui::Columns(3, "TransactionSummary", false);
    ImGui::Text("Income");
    ImGui::TextColored(ImVec4(0.35f, 0.85f, 0.45f, 1.0f), "$%.2f", income);
    ImGui::NextColumn();
    ImGui::Text("Expenses");
    ImGui::TextColored(ImVec4(0.95f, 0.45f, 0.45f, 1.0f), "$%.2f", expenses);
    ImGui::NextColumn();
    ImGui::Text("Net Balance");
    ImGui::TextColored(balance >= 0.0
                          ? ImVec4(0.35f, 0.85f, 0.45f, 1.0f)
                          : ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                      "$%.2f", balance);
    ImGui::Columns(1);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Add Transaction");

    ImGui::SetNextItemWidth(150.0f);
    ImGui::InputDouble("Amount##add", &addAmount, 1.0, 10.0, "%.2f");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(130.0f);
    ImGui::Combo("Type##add", &addType, types, IM_ARRAYSIZE(types));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(230.0f);
    ImGui::InputText("Description##add", addDescription, sizeof(addDescription));

    ImGui::SetNextItemWidth(130.0f);
    ImGui::InputText("Date##add", addDate, sizeof(addDate));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(180.0f);
    ImGui::InputText("Category##add", addCategory, sizeof(addCategory));
    ImGui::SameLine();

    if (ImGui::Button("Add Transaction")) {
        if (addAmount <= 0.0) {
            std::snprintf(statusText, sizeof(statusText), "Amount must be greater than zero.");
        } else if (addDescription[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Description is required.");
        } else if (!IsValidDate(addDate)) {
            std::snprintf(statusText, sizeof(statusText), "Enter a valid date in YYYY-MM-DD format.");
        } else if (addCategory[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Category is required.");
        } else {
            Transaction transaction(
                addAmount,
                std::string(addDescription),
                std::string(addDate),
                types[addType],
                std::string(addCategory)
            );

            if (tracker.addTransaction(transaction)) {
                Database* database = AppState::GetDatabase();
                if (database) database->insertTransaction(transaction);
                std::snprintf(statusText, sizeof(statusText), "Transaction added.");
                addAmount = 0.0;
                addDescription[0] = '\0';
                addCategory[0] = '\0';
            } else {
                std::snprintf(statusText, sizeof(statusText), "Could not add transaction.");
            }
        }
    }

    if (statusText[0] != '\0') {
        ImGui::SameLine();
        ImGui::TextUnformatted(statusText);
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Transaction History");
    ImGui::SetNextItemWidth(140.0f);
    ImGui::InputText("Month (YYYY-MM)", monthFilter, sizeof(monthFilter));

    std::vector<Transaction> transactions;
    transactions.reserve(tracker.getTransactions().size());
    for (const auto& entry : tracker.getTransactions()) {
        const Transaction& transaction = entry.second;
        if (!monthOnly ||
            transaction.getDate().substr(0, 7) == selectedMonth) {
            transactions.push_back(transaction);
        }
    }
    std::sort(transactions.begin(), transactions.end(),
              [](const Transaction& left, const Transaction& right) {
                  if (left.getDate() == right.getDate())
                      return left.getId() > right.getId();
                  return left.getDate() > right.getDate();
              });

    if (ImGui::BeginTable("TransactionsTable", 7,
                          ImGuiTableFlags_Borders |
                          ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_Resizable |
                          ImGuiTableFlags_ScrollY,
                          ImVec2(0.0f, 280.0f))) {
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Description", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, 90.0f);
        ImGui::TableSetupColumn("Amount", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Edit", ImGuiTableColumnFlags_WidthFixed, 55.0f);
        ImGui::TableSetupColumn("Delete", ImGuiTableColumnFlags_WidthFixed, 65.0f);
        ImGui::TableHeadersRow();

        for (const Transaction& transaction : transactions) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(transaction.getDate().c_str());

            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(transaction.getDescription().c_str());

            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(transaction.getCategory().c_str());

            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(transaction.getType().c_str());

            ImGui::TableSetColumnIndex(4);
            ImGui::Text("$%.2f", transaction.getAmount());

            ImGui::TableSetColumnIndex(5);
            ImGui::PushID(transaction.getId());
            if (ImGui::SmallButton("Edit")) {
                editingId = transaction.getId();
                editAmount = transaction.getAmount();
                std::snprintf(editDescription, sizeof(editDescription), "%s",
                              transaction.getDescription().c_str());
                std::snprintf(editDate, sizeof(editDate), "%s",
                              transaction.getDate().c_str());
                std::snprintf(editCategory, sizeof(editCategory), "%s",
                              transaction.getCategory().c_str());
                editType = transaction.getType() == "Income" ? 0 : 1;
                ImGui::OpenPopup("Edit Transaction");
            }

            ImGui::TableSetColumnIndex(6);
            if (ImGui::SmallButton("Delete")) {
                if (tracker.deleteTransaction(transaction.getId())) {
                    Database* database = AppState::GetDatabase();
                    if (database) database->deleteTransaction(transaction.getId());
                    std::snprintf(statusText, sizeof(statusText), "Transaction deleted.");
                }
            }
            ImGui::PopID();
        }

        ImGui::EndTable();
    }

    if (transactions.empty()) {
        ImGui::TextDisabled(monthOnly
                                ? "No transactions for this month."
                                : "No transactions yet.");
    }

    if (ImGui::BeginPopupModal("Edit Transaction", nullptr,
                               ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::InputDouble("Amount##edit", &editAmount, 1.0, 10.0, "%.2f");
        ImGui::Combo("Type##edit", &editType, types, IM_ARRAYSIZE(types));
        ImGui::InputText("Description##edit", editDescription,
                         sizeof(editDescription));
        ImGui::InputText("Date##edit", editDate, sizeof(editDate));
        ImGui::InputText("Category##edit", editCategory,
                         sizeof(editCategory));

        if (ImGui::Button("Save")) {
            if (editAmount <= 0.0) {
                std::snprintf(statusText, sizeof(statusText),
                              "Amount must be greater than zero.");
            } else if (editDescription[0] == '\0' ||
                       editCategory[0] == '\0') {
                std::snprintf(statusText, sizeof(statusText),
                              "Description and category are required.");
            } else if (!IsValidDate(editDate)) {
                std::snprintf(statusText, sizeof(statusText),
                              "Enter a valid date in YYYY-MM-DD format.");
            } else {
                Transaction updated(
                    editingId,
                    editAmount,
                    std::string(editDescription),
                    std::string(editDate),
                    types[editType],
                    std::string(editCategory)
                );
                if (tracker.editTransaction(editingId, updated)) {
                    Database* database = AppState::GetDatabase();
                    if (database) database->editTransaction(editingId, updated);
                    std::snprintf(statusText, sizeof(statusText),
                                  "Transaction updated.");
                }
                ImGui::CloseCurrentPopup();
            }
        }

        ImGui::SameLine();
        if (ImGui::Button("Cancel")) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}