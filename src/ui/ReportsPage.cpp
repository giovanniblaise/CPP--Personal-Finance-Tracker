#include "ReportsPage.h"
#include "AppState.h"
#include "imgui.h"
#include "implot.h"

#include <ctime>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace {
char reportMonth[8] = "";

bool IsValidMonth(const char* value) {
    if (std::strlen(value) != 7 || value[4] != '-') return false;
    for (int i = 0; i < 7; ++i) {
        if (i == 4) continue;
        if (value[i] < '0' || value[i] > '9') return false;
    }
    int month = (value[5]-'0')*10 + (value[6]-'0');
    return month >= 1 && month <= 12;
}

void InitializeMonth() {
    static bool initialized = false;
    if (initialized) return;
    initialized = true;
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    if (local) std::strftime(reportMonth, sizeof(reportMonth), "%Y-%m", local);
}
}

void ShowReportsPage() {
    InitializeMonth();
    Tracker& tracker = AppState::GetTracker();

    ImGui::Text("Reports");
    ImGui::Separator();

    ImGui::SetNextItemWidth(140.0f);
    ImGui::InputText("Month (YYYY-MM)", reportMonth, sizeof(reportMonth));

    if (!IsValidMonth(reportMonth)) {
        ImGui::TextColored(ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                           "Enter a valid YYYY-MM month.");
        return;
    }

    std::string month(reportMonth);
    double income = tracker.monthlyIncome(month);
    double expenses = tracker.monthlyExpenses(month);
    double balance = income - expenses;

    ImGui::Spacing();
    ImGui::Text("Monthly Financial Summary");
    ImGui::Columns(3, "ReportSummary", false);
    ImGui::Text("Income"); ImGui::Text("$%.2f", income);
    ImGui::NextColumn();
    ImGui::Text("Expenses"); ImGui::Text("$%.2f", expenses);
    ImGui::NextColumn();
    ImGui::Text("Balance"); ImGui::Text("$%.2f", balance);
    ImGui::Columns(1);

    ImGui::Spacing();
    ImGui::Text("Income vs Expenses");
    if (ImPlot::BeginPlot("Income and Expenses", ImVec2(-1, 220))) {
        double values[] = {income, expenses};
        const char* labels[] = {"Income", "Expenses"};
        ImPlot::SetupAxes("Type", "Amount ($)");
        ImPlot::SetupAxisTicks(ImAxis_X1, 0, 1, 2, labels);
        ImPlot::PlotBars("Amount", values, 2, 0.6);
        ImPlot::EndPlot();
    }

    std::map<std::string, double> spending;
    for (const auto& entry : tracker.getTransactions()) {
        const Transaction& transaction = entry.second;
        if (transaction.getDate().substr(0, 7) == month &&
            transaction.getType() == "Expense") {
            spending[transaction.getCategory()] += transaction.getAmount();
        }
    }

    ImGui::Spacing();
    ImGui::Text("Category Spending");
    if (spending.empty()) {
        ImGui::TextDisabled("No expenses recorded for this month.");
    } else {
        std::vector<double> values;
        std::vector<std::string> categoryNames;
        for (const auto& entry : spending) {
            categoryNames.push_back(entry.first);
            values.push_back(entry.second);
        }
        std::vector<const char*> categoryLabels;
        for (const std::string& name : categoryNames) categoryLabels.push_back(name.c_str());

        if (ImPlot::BeginPlot("Category Spending", ImVec2(-1, 260))) {
            ImPlot::SetupAxes("Category", "Amount ($)");
            if (categoryNames.size() == 1) {
                const char* oneCategoryLabels[] = {categoryLabels[0], ""};
                ImPlot::SetupAxisTicks(ImAxis_X1, 0.0, 1.0, 2,
                                       oneCategoryLabels);
            } else {
                ImPlot::SetupAxisTicks(ImAxis_X1, 0.0,
                                       static_cast<double>(categoryNames.size() - 1),
                                       static_cast<int>(categoryNames.size()),
                                       categoryLabels.data());
            }
            ImPlot::PlotBars("Spent", values.data(),
                             static_cast<int>(values.size()), 0.6);
            ImPlot::EndPlot();
        }

        if (ImGui::BeginTable("CategorySpendingTable", 2,
                              ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                              ImGuiTableFlags_Resizable)) {
            ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Spent", ImGuiTableColumnFlags_WidthFixed, 120.0f);
            ImGui::TableHeadersRow();
            for (const auto& entry : spending) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::TextUnformatted(entry.first.c_str());
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("$%.2f", entry.second);
            }
            ImGui::EndTable();
        }
    }
}