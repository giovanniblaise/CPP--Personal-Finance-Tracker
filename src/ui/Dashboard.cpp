#include "Dashboard.h"
#include "AppState.h"
#include "imgui.h"
#include "implot.h"

#include <algorithm>
#include <ctime>
#include <cstdio>
#include <string>
#include <vector>

void ShowDashboard() {
    Tracker& tracker = AppState::GetTracker();
    char currentMonth[8] = "";
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    if (local) std::strftime(currentMonth, sizeof(currentMonth), "%Y-%m", local);
    std::string month(currentMonth);

    double income = tracker.monthlyIncome(month);
    double expenses = tracker.monthlyExpenses(month);
    double balance = tracker.monthlyBalance(month);

    ImGui::Text("Dashboard");
    ImGui::Separator();

    ImGui::Spacing();

    ImGui::Text("Financial Overview");

    ImGui::Columns(3, nullptr, false);

    ImGui::Text("Total Income");
    ImGui::Text("$%.2f", income);

    ImGui::NextColumn();

    ImGui::Text("Total Expenses");
    ImGui::Text("$%.2f", expenses);

    ImGui::NextColumn();

    ImGui::Text("Current Balance");
    ImGui::Text("$%.2f", balance);

    ImGui::Columns(1);

    ImGui::Spacing();
    ImGui::Separator();

    ImGui::Text("Recent Transactions");
    std::vector<Transaction> transactions;
    for (const auto& entry : tracker.getTransactions()) transactions.push_back(entry.second);
    std::sort(transactions.begin(), transactions.end(),
              [](const Transaction& a, const Transaction& b) {
                  if (a.getDate() == b.getDate()) return a.getId() > b.getId();
                  return a.getDate() > b.getDate();
              });

    if (transactions.empty()) {
        ImGui::TextDisabled("No transactions yet.");
    } else {
        if (ImGui::BeginTable("RecentTransactions", 5,
                              ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                              ImGuiTableFlags_Resizable,
                              ImVec2(0.0f, 180.0f))) {
            ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 100.0f);
            ImGui::TableSetupColumn("Description", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthFixed, 120.0f);
            ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, 90.0f);
            ImGui::TableSetupColumn("Amount", ImGuiTableColumnFlags_WidthFixed, 100.0f);
            ImGui::TableHeadersRow();
            int shown = 0;
            for (const Transaction& transaction : transactions) {
                if (++shown > 5) break;
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted(transaction.getDate().c_str());
                ImGui::TableSetColumnIndex(1); ImGui::TextUnformatted(transaction.getDescription().c_str());
                ImGui::TableSetColumnIndex(2); ImGui::TextUnformatted(transaction.getCategory().c_str());
                ImGui::TableSetColumnIndex(3); ImGui::TextUnformatted(transaction.getType().c_str());
                ImGui::TableSetColumnIndex(4); ImGui::Text("$%.2f", transaction.getAmount());
            }
            ImGui::EndTable();
        }
    }

    ImGui::Spacing();
    ImGui::Text("Budget Overview");
    bool hasBudget = false;
    for (const auto& entry : tracker.getBudgets()) {
        if (entry.second.getMonth() == month) {
            hasBudget = true;
            break;
        }
    }
    if (!hasBudget) {
        ImGui::TextDisabled("No budgets created for this month.");
    } else {
        if (ImPlot::BeginPlot("Budget Spending", ImVec2(-1, 240))) {
            std::vector<std::string> labels;
            std::vector<double> limits;
            std::vector<double> spent;
            for (const auto& entry : tracker.getBudgets()) {
                const MonthlyBudget& budget = entry.second;
                if (budget.getMonth() == month) {
                    labels.push_back(budget.getCategory());
                    limits.push_back(budget.getAmount());
                    spent.push_back(budget.getSpent());
                }
            }
            std::vector<const char*> labelPointers;
            for (const std::string& label : labels) labelPointers.push_back(label.c_str());
            ImPlot::SetupAxes("Category", "Amount ($)");
            ImPlot::SetupAxisTicks(ImAxis_X1, 0.0,
                                   static_cast<double>(labels.size() - 1),
                                   static_cast<int>(labels.size()),
                                   labelPointers.data());
            ImPlot::PlotBars("Limit", limits.data(),
                             static_cast<int>(labels.size()), 0.35, -0.15);
            ImPlot::PlotBars("Spent", spent.data(),
                             static_cast<int>(labels.size()), 0.35, 0.15);
            ImPlot::EndPlot();
        }
    }
}