#include "TransactionsPage.h"
#include "Tracker.h"
#include "AppState.h"
#include "Transaction.h"
#include "AppCategories.h"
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
int addCategoryPreset = kPresetCategoryCount - 1;

char editDescription[128] = "";
char editDate[11] = "";
char editCategory[64] = "";
double editAmount = 0.0;
int editType = 1;
int editingId = -1;
int editCategoryPreset = kPresetCategoryCount - 1;
char statusText[128] = "";

void SetCategoryPreset(int& preset, char* category, std::size_t size,
                       const std::string& value) {
    preset = kPresetCategoryCount - 1;
    for (int i = 0; i < kPresetCategoryCount; ++i) {
        if (value == kPresetCategories[i]) {
            preset = i;
            category[0] = '\0';
            return;
        }
    }
    std::snprintf(category, size, "%s", value.c_str());
}

const char* SelectedCategory(int preset, char* customCategory) {
    if (preset >= 0 && preset < kPresetCategoryCount &&
        preset != kPresetCategoryCount - 1) {
        return kPresetCategories[preset];
    }
    return customCategory;
}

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

    if (ImGui::BeginTable("AddTransactionFields", 2,
                          ImGuiTableFlags_SizingFixedFit)) {
        ImGui::TableSetupColumn("Field", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Amount");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputDouble("##addAmount", &addAmount, 1.0, 10.0, "%.2f");
        if (addAmount < 0.0) addAmount = 0.0;

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Type");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::Combo("##addType", &addType, types, IM_ARRAYSIZE(types));

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Description");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(260.0f);
        ImGui::InputText("##addDescription", addDescription,
                         sizeof(addDescription));

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Date");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputText("##addDate", addDate, sizeof(addDate));

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Category");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::Combo("##addCategory", &addCategoryPreset,
                     kPresetCategories, kPresetCategoryCount);
        if (addCategoryPreset == kPresetCategoryCount - 1) {
            ImGui::SameLine();
            ImGui::SetNextItemWidth(180.0f);
            ImGui::InputText("##addCustomCategory", addCategory,
                             sizeof(addCategory));
        }
        ImGui::EndTable();
    }

    if (ImGui::Button("Add Transaction")) {
        if (addAmount <= 0.0) {
            std::snprintf(statusText, sizeof(statusText), "Amount must be greater than zero.");
        } else if (addDescription[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Description is required.");
        } else if (!IsValidDate(addDate)) {
            std::snprintf(statusText, sizeof(statusText), "Enter a valid date in YYYY-MM-DD format.");
        } else if (SelectedCategory(addCategoryPreset, addCategory)[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Category is required.");
        } else {
            Transaction transaction(
                addAmount,
                std::string(addDescription),
                std::string(addDate),
                types[addType],
                SelectedCategory(addCategoryPreset, addCategory)
            );

            if (tracker.addTransaction(transaction)) {
                Database* database = AppState::GetDatabase();
                if (database && database->insertTransaction(transaction)) {
                    std::snprintf(statusText, sizeof(statusText), "Transaction added.");
                    addAmount = 0.0;
                    addDescription[0] = '\0';
                    addCategory[0] = '\0';
                } else if (database) {
                    tracker.deleteTransaction(transaction.getId());
                    std::snprintf(statusText, sizeof(statusText), "Could not save transaction to database.");
                } else {
                    std::snprintf(statusText, sizeof(statusText), "Transaction added.");
                    addAmount = 0.0;
                    addDescription[0] = '\0';
                    addCategory[0] = '\0';
                }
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
            ImGui::PushID(transaction.getId());
            if (editingId == transaction.getId()) {
                ImGui::SetNextItemWidth(95.0f);
                ImGui::InputText("##tableDate", editDate, sizeof(editDate));
            } else {
                ImGui::TextUnformatted(transaction.getDate().c_str());
            }

            ImGui::TableSetColumnIndex(1);
            if (editingId == transaction.getId()) {
                ImGui::SetNextItemWidth(-1.0f);
                ImGui::InputText("##tableDescription", editDescription,
                                 sizeof(editDescription));
            } else {
                ImGui::TextUnformatted(transaction.getDescription().c_str());
            }

            ImGui::TableSetColumnIndex(2);
            if (editingId == transaction.getId()) {
                ImGui::SetNextItemWidth(115.0f);
                ImGui::Combo("##tableCategory", &editCategoryPreset,
                             kPresetCategories, kPresetCategoryCount);
                if (editCategoryPreset == kPresetCategoryCount - 1) {
                    ImGui::SetNextItemWidth(115.0f);
                    ImGui::InputText("##tableCustomCategory", editCategory,
                                     sizeof(editCategory));
                }
            } else {
                ImGui::TextUnformatted(transaction.getCategory().c_str());
            }

            ImGui::TableSetColumnIndex(3);
            if (editingId == transaction.getId()) {
                ImGui::SetNextItemWidth(85.0f);
                ImGui::Combo("##tableType", &editType, types, IM_ARRAYSIZE(types));
            } else {
                ImGui::TextUnformatted(transaction.getType().c_str());
            }

            ImGui::TableSetColumnIndex(4);
            if (editingId == transaction.getId()) {
                ImGui::SetNextItemWidth(95.0f);
                ImGui::InputDouble("##tableAmount", &editAmount, 1.0, 10.0, "%.2f");
                if (editAmount < 0.0) editAmount = 0.0;
            } else {
                ImGui::Text("$%.2f", transaction.getAmount());
            }

            ImGui::TableSetColumnIndex(5);
            if (editingId == transaction.getId()) {
                if (ImGui::SmallButton("Save")) {
                    if (editAmount <= 0.0) {
                        std::snprintf(statusText, sizeof(statusText),
                                      "Amount must be greater than zero.");
                    } else if (editDescription[0] == '\0' ||
                               SelectedCategory(editCategoryPreset, editCategory)[0] == '\0') {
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
                            SelectedCategory(editCategoryPreset, editCategory)
                        );
                        Database* database = AppState::GetDatabase();
                        if (database && !database->editTransaction(editingId, updated)) {
                            std::snprintf(statusText, sizeof(statusText),
                                          "Could not update transaction in database.");
                        } else if (tracker.editTransaction(editingId, updated)) {
                            std::snprintf(statusText, sizeof(statusText),
                                          "Transaction updated.");
                            editingId = -1;
                        }
                    }
                }
                if (ImGui::SmallButton("Cancel")) {
                    editingId = -1;
                }
            } else if (ImGui::SmallButton("Edit")) {
                editingId = transaction.getId();
                editAmount = transaction.getAmount();
                std::snprintf(editDescription, sizeof(editDescription), "%s",
                              transaction.getDescription().c_str());
                std::snprintf(editDate, sizeof(editDate), "%s",
                              transaction.getDate().c_str());
                std::snprintf(editCategory, sizeof(editCategory), "%s",
                              transaction.getCategory().c_str());
                SetCategoryPreset(editCategoryPreset, editCategory,
                                  sizeof(editCategory),
                                  transaction.getCategory());
                editType = transaction.getType() == "Income" ? 0 : 1;
            }

            ImGui::TableSetColumnIndex(6);
            if (ImGui::SmallButton("Delete")) {
                Database* database = AppState::GetDatabase();
                if (database && !database->deleteTransaction(transaction.getId())) {
                    std::snprintf(statusText, sizeof(statusText),
                                  "Could not delete transaction in database.");
                } else if (tracker.deleteTransaction(transaction.getId())) {
                    std::snprintf(statusText, sizeof(statusText),
                                  "Transaction deleted.");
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
        if (ImGui::BeginTable("EditTransactionFields", 2,
                              ImGuiTableFlags_SizingFixedFit)) {
            ImGui::TableSetupColumn("Field", ImGuiTableColumnFlags_WidthFixed, 110.0f);
            ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Amount");
            ImGui::TableSetColumnIndex(1);
            ImGui::SetNextItemWidth(180.0f);
            ImGui::InputDouble("##editAmount", &editAmount, 1.0, 10.0, "%.2f");
            if (editAmount < 0.0) editAmount = 0.0;

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Type");
            ImGui::TableSetColumnIndex(1);
            ImGui::SetNextItemWidth(180.0f);
            ImGui::Combo("##editType", &editType, types, IM_ARRAYSIZE(types));

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Description");
            ImGui::TableSetColumnIndex(1);
            ImGui::SetNextItemWidth(260.0f);
            ImGui::InputText("##editDescription", editDescription,
                             sizeof(editDescription));

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Date");
            ImGui::TableSetColumnIndex(1);
            ImGui::SetNextItemWidth(180.0f);
            ImGui::InputText("##editDate", editDate, sizeof(editDate));

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Category");
            ImGui::TableSetColumnIndex(1);
            ImGui::SetNextItemWidth(180.0f);
            ImGui::Combo("##editCategory", &editCategoryPreset,
                         kPresetCategories, kPresetCategoryCount);
            if (editCategoryPreset == kPresetCategoryCount - 1) {
                ImGui::SameLine();
                ImGui::SetNextItemWidth(180.0f);
                ImGui::InputText("##editCustomCategory", editCategory,
                                 sizeof(editCategory));
            }
            ImGui::EndTable();
        }

        if (ImGui::Button("Save")) {
            if (editAmount <= 0.0) {
                std::snprintf(statusText, sizeof(statusText),
                              "Amount must be greater than zero.");
            } else if (editDescription[0] == '\0' ||
                       SelectedCategory(editCategoryPreset, editCategory)[0] == '\0') {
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
                    SelectedCategory(editCategoryPreset, editCategory)
                );
                Database* database = AppState::GetDatabase();
                if (database && !database->editTransaction(editingId, updated)) {
                    std::snprintf(statusText, sizeof(statusText),
                                  "Could not update transaction in database.");
                } else if (tracker.editTransaction(editingId, updated)) {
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