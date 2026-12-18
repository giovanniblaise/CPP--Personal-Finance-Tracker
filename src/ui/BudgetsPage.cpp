#include "BudgetsPage.h"
#include "AppState.h"
#include "Budget.h"
#include "AppCategories.h"
#include "imgui.h"

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <cstring>
#include <string>
#include <vector>

namespace {
char monthValue[8] = "";
char description[128] = "";
char category[64] = "";
int categoryPreset = kPresetCategoryCount - 1;
double amount = 0.0;
char statusText[128] = "";

char editMonth[8] = "";
char editDescription[128] = "";
char editCategory[64] = "";
double editAmount = 0.0;
int editingId = -1;
int editCategoryPreset = kPresetCategoryCount - 1;

const char* BudgetCategory(int preset, char* custom) {
    if (preset >= 0 && preset < kPresetCategoryCount &&
        preset != kPresetCategoryCount - 1) {
        return kPresetCategories[preset];
    }
    return custom;
}

bool IsValidMonth(const char* value) {
    if (std::strlen(value) != 7 || value[4] != '-') return false;
    int month = (value[5]-'0')*10 + (value[6]-'0');
    for (int i = 0; i < 7; ++i) {
        if (i == 4) continue;
        if (value[i] < '0' || value[i] > '9') return false;
    }
    return month >= 1 && month <= 12;
}

void InitializeMonth() {
    static bool initialized = false;
    if (initialized) return;
    initialized = true;
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    if (local) std::strftime(monthValue, sizeof(monthValue), "%Y-%m", local);
}
}

void ShowBudgetsPage() {
    InitializeMonth();
    Tracker& tracker = AppState::GetTracker();
    Database* database = AppState::GetDatabase();

    ImGui::Text("Budgets");
    ImGui::Separator();

    ImGui::Text("Create Budget");
    if (ImGui::BeginTable("CreateBudgetFields", 2,
                          ImGuiTableFlags_SizingFixedFit)) {
        ImGui::TableSetupColumn("Field", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Month");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputText("##createBudgetMonth", monthValue, sizeof(monthValue));

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Limit");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputDouble("##createBudgetLimit", &amount, 10.0, 100.0, "%.2f");
        if (amount < 0.0) amount = 0.0;

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Category");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::Combo("##createBudgetCategory", &categoryPreset,
                     kPresetCategories, kPresetCategoryCount);
        if (categoryPreset == kPresetCategoryCount - 1) {
            ImGui::SameLine();
            ImGui::SetNextItemWidth(180.0f);
            ImGui::InputText("##createBudgetCustomCategory", category,
                             sizeof(category));
        }

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Description");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(260.0f);
        ImGui::InputText("##createBudgetDescription", description,
                         sizeof(description));
        ImGui::EndTable();
    }

    if (ImGui::Button("Create Budget")) {
        if (!IsValidMonth(monthValue)) {
            std::snprintf(statusText, sizeof(statusText), "Enter a valid month.");
        } else if (amount <= 0.0) {
            std::snprintf(statusText, sizeof(statusText), "Limit must be greater than zero.");
        } else if (BudgetCategory(categoryPreset, category)[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Category is required.");
        } else {
            MonthlyBudget budget(amount, description[0] ? description : "Monthly Budget",
                                 monthValue, 0.0,
                                 BudgetCategory(categoryPreset, category));
            if (tracker.addBudget(budget)) {
                if (database && !database->insertBudget(budget)) {
                    tracker.deleteBudget(budget.getId());
                    std::snprintf(statusText, sizeof(statusText), "Could not save budget to database.");
                } else {
                    std::snprintf(statusText, sizeof(statusText), "Budget created.");
                    amount = 0.0;
                    description[0] = '\0';
                    category[0] = '\0';
                }
            } else {
                std::snprintf(statusText, sizeof(statusText), "Could not create budget.");
            }
        }
    }
    if (statusText[0]) {
        ImGui::SameLine();
        ImGui::TextUnformatted(statusText);
    }

    ImGui::Spacing();
    ImGui::Separator();

    std::vector<MonthlyBudget> budgets;
    for (const auto& entry : tracker.getBudgets()) budgets.push_back(entry.second);
    std::sort(budgets.begin(), budgets.end(),
              [](const MonthlyBudget& a, const MonthlyBudget& b) {
                  if (a.getMonth() == b.getMonth()) return a.getId() > b.getId();
                  return a.getMonth() > b.getMonth();
              });

    if (ImGui::BeginTable("BudgetsTable", 8,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY,
                          ImVec2(0.0f, 330.0f))) {
        ImGui::TableSetupColumn("Month", ImGuiTableColumnFlags_WidthFixed, 90.0f);
        ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthFixed, 120.0f);
        ImGui::TableSetupColumn("Description", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Limit", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Spent", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Remaining", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Edit", ImGuiTableColumnFlags_WidthFixed, 55.0f);
        ImGui::TableSetupColumn("Delete", ImGuiTableColumnFlags_WidthFixed, 65.0f);
        ImGui::TableHeadersRow();

        for (const MonthlyBudget& budget : budgets) {
            ImGui::TableNextRow();
            ImGui::PushID(budget.getId());

            ImGui::TableSetColumnIndex(0);
            if (editingId == budget.getId()) {
                ImGui::SetNextItemWidth(85.0f);
                ImGui::InputText("##budgetTableMonth", editMonth, sizeof(editMonth));
            } else {
                ImGui::TextUnformatted(budget.getMonth().c_str());
            }

            ImGui::TableSetColumnIndex(1);
            if (editingId == budget.getId()) {
                ImGui::SetNextItemWidth(115.0f);
                ImGui::Combo("##budgetTableCategory", &editCategoryPreset,
                             kPresetCategories, kPresetCategoryCount);
                if (editCategoryPreset == kPresetCategoryCount - 1) {
                    ImGui::SetNextItemWidth(115.0f);
                    ImGui::InputText("##budgetTableCustomCategory", editCategory,
                                     sizeof(editCategory));
                }
            } else {
                ImGui::TextUnformatted(budget.getCategory().c_str());
            }

            ImGui::TableSetColumnIndex(2);
            if (editingId == budget.getId()) {
                ImGui::SetNextItemWidth(-1.0f);
                ImGui::InputText("##budgetTableDescription", editDescription,
                                 sizeof(editDescription));
            } else {
                ImGui::TextUnformatted(budget.getDescription().c_str());
            }

            ImGui::TableSetColumnIndex(3);
            if (editingId == budget.getId()) {
                ImGui::SetNextItemWidth(95.0f);
                ImGui::InputDouble("##budgetTableLimit", &editAmount, 10.0, 100.0, "%.2f");
                if (editAmount < 0.0) editAmount = 0.0;
            } else {
                ImGui::Text("$%.2f", budget.getAmount());
            }

            ImGui::TableSetColumnIndex(4); ImGui::Text("$%.2f", budget.getSpent());
            ImGui::TableSetColumnIndex(5);
            ImGui::TextColored(budget.budgetLeft() >= 0.0
                                   ? ImVec4(0.35f, 0.85f, 0.45f, 1.0f)
                                   : ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                               "$%.2f", budget.budgetLeft());

            ImGui::TableSetColumnIndex(6);
            if (editingId == budget.getId()) {
                if (ImGui::SmallButton("Save")) {
                    if (!IsValidMonth(editMonth) || editAmount <= 0.0 ||
                        BudgetCategory(editCategoryPreset, editCategory)[0] == '\0') {
                        std::snprintf(statusText, sizeof(statusText),
                                      "Enter a valid month, limit, and category.");
                    } else {
                        MonthlyBudget updated(
                            editingId, editAmount, editDescription,
                            editMonth, 0.0,
                            BudgetCategory(editCategoryPreset, editCategory));
                        if (database && !database->editBudget(editingId, updated)) {
                            std::snprintf(statusText, sizeof(statusText),
                                          "Could not update budget in database.");
                        } else if (tracker.editBudget(editingId, updated)) {
                            std::snprintf(statusText, sizeof(statusText),
                                          "Budget updated.");
                            editingId = -1;
                        }
                    }
                }
                if (ImGui::SmallButton("Cancel")) editingId = -1;
            } else if (ImGui::SmallButton("Edit")) {
                editingId = budget.getId();
                editAmount = budget.getAmount();
                std::snprintf(editMonth, sizeof(editMonth), "%s", budget.getMonth().c_str());
                std::snprintf(editDescription, sizeof(editDescription), "%s", budget.getDescription().c_str());
                std::snprintf(editCategory, sizeof(editCategory), "%s", budget.getCategory().c_str());
                editCategoryPreset = kPresetCategoryCount - 1;
                for (int i = 0; i < kPresetCategoryCount; ++i) {
                    if (budget.getCategory() == kPresetCategories[i]) {
                        editCategoryPreset = i;
                        editCategory[0] = '\0';
                        break;
                    }
                }
            }
            ImGui::TableSetColumnIndex(7);
            if (ImGui::SmallButton("Delete")) {
                if (database && !database->deleteBudget(budget.getId())) {
                    std::snprintf(statusText, sizeof(statusText),
                                  "Could not delete budget in database.");
                } else if (tracker.deleteBudget(budget.getId())) {
                    std::snprintf(statusText, sizeof(statusText),
                                  "Budget deleted.");
                }
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (budgets.empty()) ImGui::TextDisabled("No budgets created yet.");

}