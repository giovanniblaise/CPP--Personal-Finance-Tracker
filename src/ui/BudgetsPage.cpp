#include "BudgetsPage.h"
#include "AppState.h"
#include "Budget.h"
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
double amount = 0.0;
char statusText[128] = "";

char editMonth[8] = "";
char editDescription[128] = "";
char editCategory[64] = "";
double editAmount = 0.0;
int editingId = -1;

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
    ImGui::SetNextItemWidth(150.0f);
    ImGui::InputText("Month (YYYY-MM)##budget", monthValue, sizeof(monthValue));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(150.0f);
    ImGui::InputDouble("Limit##budget", &amount, 10.0, 100.0, "%.2f");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(160.0f);
    ImGui::InputText("Category##budget", category, sizeof(category));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(220.0f);
    ImGui::InputText("Description##budget", description, sizeof(description));
    ImGui::SameLine();

    if (ImGui::Button("Create Budget")) {
        if (!IsValidMonth(monthValue)) {
            std::snprintf(statusText, sizeof(statusText), "Enter a valid month.");
        } else if (amount <= 0.0) {
            std::snprintf(statusText, sizeof(statusText), "Limit must be greater than zero.");
        } else if (category[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Category is required.");
        } else {
            MonthlyBudget budget(amount, description[0] ? description : "Monthly Budget",
                                 monthValue, 0.0, category);
            if (tracker.addBudget(budget)) {
                if (database) database->insertBudget(budget);
                std::snprintf(statusText, sizeof(statusText), "Budget created.");
                amount = 0.0;
                description[0] = '\0';
                category[0] = '\0';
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
            ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted(budget.getMonth().c_str());
            ImGui::TableSetColumnIndex(1); ImGui::TextUnformatted(budget.getCategory().c_str());
            ImGui::TableSetColumnIndex(2); ImGui::TextUnformatted(budget.getDescription().c_str());
            ImGui::TableSetColumnIndex(3); ImGui::Text("$%.2f", budget.getAmount());
            ImGui::TableSetColumnIndex(4); ImGui::Text("$%.2f", budget.getSpent());
            ImGui::TableSetColumnIndex(5);
            ImGui::TextColored(budget.budgetLeft() >= 0.0
                                   ? ImVec4(0.35f, 0.85f, 0.45f, 1.0f)
                                   : ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                               "$%.2f", budget.budgetLeft());

            ImGui::TableSetColumnIndex(6);
            ImGui::PushID(budget.getId());
            if (ImGui::SmallButton("Edit")) {
                editingId = budget.getId();
                editAmount = budget.getAmount();
                std::snprintf(editMonth, sizeof(editMonth), "%s", budget.getMonth().c_str());
                std::snprintf(editDescription, sizeof(editDescription), "%s", budget.getDescription().c_str());
                std::snprintf(editCategory, sizeof(editCategory), "%s", budget.getCategory().c_str());
                ImGui::OpenPopup("Edit Budget");
            }
            ImGui::TableSetColumnIndex(7);
            if (ImGui::SmallButton("Delete")) {
                if (tracker.deleteBudget(budget.getId())) {
                    if (database) database->deleteBudget(budget.getId());
                    std::snprintf(statusText, sizeof(statusText), "Budget deleted.");
                }
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (budgets.empty()) ImGui::TextDisabled("No budgets created yet.");

    if (ImGui::BeginPopupModal("Edit Budget", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::InputText("Month##editbudget", editMonth, sizeof(editMonth));
        ImGui::InputDouble("Limit##editbudget", &editAmount, 10.0, 100.0, "%.2f");
        ImGui::InputText("Category##editbudget", editCategory, sizeof(editCategory));
        ImGui::InputText("Description##editbudget", editDescription, sizeof(editDescription));
        if (ImGui::Button("Save")) {
            if (!IsValidMonth(editMonth) || editAmount <= 0.0 ||
                editCategory[0] == '\0') {
                std::snprintf(statusText, sizeof(statusText), "Enter a valid month, limit, and category.");
            } else {
                MonthlyBudget updated(editingId, editAmount, editDescription,
                                      editMonth, 0.0, editCategory);
                if (tracker.editBudget(editingId, updated)) {
                    if (database) database->editBudget(editingId, updated);
                    std::snprintf(statusText, sizeof(statusText), "Budget updated.");
                }
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}