#include "Dashboard.h"
#include "AppState.h"
#include "imgui.h"
#include "implot.h"

#include <algorithm>
#include <ctime>
#include <cstdio>
#include <map>
#include <map>
#include <utility>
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

    double totalBudget = 0.0;
    double totalSpent = 0.0;
    bool hasOverallBudget = false;

    std::vector<std::string> labels;
    std::vector<double> limits;
    std::vector<double> spent;

    for (const auto& entry : tracker.getBudgets()) {
        const MonthlyBudget& budget = entry.second;

        if (budget.getMonth() != month) {
            continue;
        }

        if (budget.getCategory() == "All") {
            totalBudget = budget.getAmount();
            totalSpent = budget.getSpent();
            hasOverallBudget = true;
        } else {
            if (!hasOverallBudget) {
                totalBudget += budget.getAmount();
                totalSpent += budget.getSpent();
            }

            labels.push_back(budget.getCategory());
            limits.push_back(budget.getAmount());
            spent.push_back(budget.getSpent());
        }
    }

    if (ImGui::BeginTable("BudgetCharts", 2,
                          ImGuiTableFlags_SizingStretchSame,
                          ImVec2(0.0f, 260.0f))) {
        ImGui::TableNextColumn();
        ImGui::Text("Total Budget");
        if (ImPlot::BeginPlot("##TotalBudgetSpent", ImVec2(-1, 220),
                              ImPlotFlags_NoMenus |
                              ImPlotFlags_NoMouseText |
                              ImPlotFlags_NoBoxSelect)) {
            ImPlot::SetupAxes("Category", "Amount ($)",
                              ImPlotAxisFlags_Lock |
                              ImPlotAxisFlags_NoTickLabels,
                              ImPlotAxisFlags_LockMin);
            double overviewLimits[] = {totalBudget};
            double overviewSpent[] = {std::min(totalBudget, totalSpent)};
            double yMax = std::max(totalBudget, totalSpent);
            yMax = yMax > 0.0 ? yMax * 1.15 : 1.0;
            ImPlot::SetupAxesLimits(-0.75, 0.75, 0.0, yMax, ImPlotCond_Always);
            ImPlot::PlotBars("Limit", overviewLimits, 1, 0.42, 0.0);

            ImPlotSpec greenSpec;
            greenSpec.FillColor = ImVec4(0.20f, 0.75f, 0.40f, 1.0f);
            ImPlot::PlotBars("Spent", overviewSpent, 1, 0.42, 0.0, greenSpec);

            if (totalSpent > totalBudget) {
                double xs[] = {-0.21, 0.21};
                double limitTop[] = {totalBudget, totalBudget};
                double spentTop[] = {totalSpent, totalSpent};
                ImPlotSpec redSpec;
                redSpec.FillColor = ImVec4(0.95f, 0.25f, 0.25f, 1.0f);
                ImPlot::PlotShaded("Over Limit", xs, limitTop, spentTop, 2, redSpec);
            }
            ImPlot::EndPlot();
        }

        ImGui::TableNextColumn();
        ImGui::Text("By Category");
        if (labels.empty()) {
            ImGui::TextDisabled("No budgets created for this month.");
        } else if (ImPlot::BeginPlot("##CategoryBudgetSpent", ImVec2(-1, 220),
                                     ImPlotFlags_NoMenus |
                                     ImPlotFlags_NoMouseText |
                                     ImPlotFlags_NoBoxSelect)) {
            std::vector<const char*> labelPointers;
            for (const std::string& label : labels) {
                labelPointers.push_back(label.c_str());
            }

            ImPlot::SetupAxes("Category", "Amount ($)",
                              ImPlotAxisFlags_Lock,
                              ImPlotAxisFlags_LockMin);
            if (labels.size() == 1) {
                const char* twoLabels[] = {labelPointers[0], ""};
                ImPlot::SetupAxisTicks(ImAxis_X1, 0.0, 1.0, 2, twoLabels);
                ImPlot::SetupAxesLimits(-0.75, 1.75, 0.0, 1.0, ImPlotCond_Once);
            } else {
                ImPlot::SetupAxisTicks(ImAxis_X1, 0.0,
                                       static_cast<double>(labels.size() - 1),
                                       static_cast<int>(labels.size()),
                                       labelPointers.data());
            }

            double yMax = 1.0;
            for (std::size_t i = 0; i < limits.size(); ++i) {
                yMax = std::max(yMax, std::max(limits[i], spent[i]));
            }
            yMax *= 1.15;
            ImPlot::SetupAxesLimits(-0.75,
                                    static_cast<double>(labels.size()) - 0.25,
                                    0.0, yMax, ImPlotCond_Always);

            ImPlot::PlotBars("Limit", limits.data(),
                             static_cast<int>(limits.size()), 0.62);
            ImPlotSpec greenSpec;
            greenSpec.FillColor = ImVec4(0.20f, 0.75f, 0.40f, 1.0f);
            ImPlot::PlotBars("Spent", spent.data(),
                             static_cast<int>(spent.size()), 0.62, 0.0, greenSpec);

            for (std::size_t i = 0; i < limits.size(); ++i) {
                if (spent[i] <= limits[i]) continue;
                const char* overName = i == 0 ? "Over Limit" : "##OverLimit";
                double xs[] = {static_cast<double>(i) - 0.31,
                               static_cast<double>(i) + 0.31};
                double limitTop[] = {limits[i], limits[i]};
                double spentTop[] = {spent[i], spent[i]};
                ImPlotSpec redSpec;
                redSpec.FillColor = ImVec4(0.95f, 0.25f, 0.25f, 1.0f);
                ImPlot::PlotShaded(overName, xs, limitTop, spentTop, 2, redSpec);
            }
            ImPlot::EndPlot();
        }
        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::Text("Balance vs Budget");
    if (ImPlot::BeginPlot("##BalanceVsBudget", ImVec2(-1, 180),
                          ImPlotFlags_NoInputs |
                          ImPlotFlags_NoMenus |
                          ImPlotFlags_NoMouseText |
                          ImPlotFlags_NoBoxSelect)) {
        double comparison[] = {balance, totalBudget, income, expenses};
        const char* comparisonLabels[] = {"Balance", "Budget", "Income", "Expenses"};
        ImPlot::SetupAxes("Category", "Amount ($)",
                          ImPlotAxisFlags_Lock,
                          ImPlotAxisFlags_Lock);
        ImPlot::SetupAxisTicks(ImAxis_X1, 0.0, 3.0, 4, comparisonLabels);
        double yMin = 0.0;
        double yMax = 0.0;
        for (double value : comparison) {
            yMin = std::min(yMin, value);
            yMax = std::max(yMax, value);
        }
        yMin = yMin < 0.0 ? yMin * 1.15 : 0.0;
        yMax = yMax > 0.0 ? yMax * 1.15 : 1.0;
        ImPlot::SetupAxesLimits(-0.75, 3.75, yMin, yMax, ImPlotCond_Always);
        ImPlot::PlotBars("Amount", comparison, 4, 0.24);
        ImPlot::EndPlot();
    }

    ImGui::Spacing();
    ImGui::Text("Income and Expenses Over Time");

    std::map<std::string, std::pair<double, double>> totalsByDate;
    for (const auto& entry : tracker.getTransactions()) {
        const Transaction& transaction = entry.second;
        if (transaction.getDate().empty()) continue;
        auto& totals = totalsByDate[transaction.getDate()];
        if (transaction.getType() == "Income") totals.first += transaction.getAmount();
        if (transaction.getType() == "Expense") totals.second += transaction.getAmount();
    }

    if (totalsByDate.empty()) {
        ImGui::TextDisabled("No transactions to chart.");
    } else {
        std::vector<std::string> dateLabels;
        std::vector<double> incomeSeries;
        std::vector<double> expenseSeries;
        for (const auto& entry : totalsByDate) {
            dateLabels.push_back(entry.first);
            incomeSeries.push_back(entry.second.first);
            expenseSeries.push_back(entry.second.second);
        }

        if (ImPlot::BeginPlot("##DashboardIncomeExpensesOverTime",
                              ImVec2(-1, 260),
                              ImPlotFlags_NoInputs |
                              ImPlotFlags_NoMenus |
                              ImPlotFlags_NoMouseText |
                              ImPlotFlags_NoBoxSelect)) {
            ImPlot::SetupAxes("Date", "Amount ($)",
                              ImPlotAxisFlags_Lock,
                              ImPlotAxisFlags_Lock);

            std::vector<const char*> tickLabels;
            for (const std::string& date : dateLabels) {
                tickLabels.push_back(date.c_str());
            }
            if (tickLabels.size() == 1) {
                const char* oneDateLabels[] = {tickLabels[0], ""};
                ImPlot::SetupAxisTicks(ImAxis_X1, 0.0, 1.0, 2,
                                       oneDateLabels);
            } else {
                ImPlot::SetupAxisTicks(ImAxis_X1, 0.0,
                                       static_cast<double>(tickLabels.size() - 1),
                                       static_cast<int>(tickLabels.size()),
                                       tickLabels.data());
            }

            double yMax = 1.0;
            for (double value : incomeSeries) yMax = std::max(yMax, value);
            for (double value : expenseSeries) yMax = std::max(yMax, value);
            yMax *= 1.15;
            ImPlot::SetupAxesLimits(
                tickLabels.size() == 1 ? -0.75 : -0.25,
                tickLabels.size() == 1
                    ? 1.75
                    : std::max(0.0, static_cast<double>(dateLabels.size() - 1) + 0.25),
                0.0, yMax, ImPlotCond_Always);

            std::vector<double> xSeries;
            for (std::size_t i = 0; i < dateLabels.size(); ++i) {
                xSeries.push_back(static_cast<double>(i));
            }
            ImPlotSpec incomeSpec;
            incomeSpec.Marker = ImPlotMarker_Circle;
            ImPlot::PlotLine("Income", xSeries.data(), incomeSeries.data(),
                             static_cast<int>(incomeSeries.size()), incomeSpec);

            ImPlotSpec expenseSpec;
            expenseSpec.LineColor = ImVec4(0.95f, 0.35f, 0.35f, 1.0f);
            expenseSpec.FillColor = ImVec4(0.95f, 0.35f, 0.35f, 1.0f);
            expenseSpec.Marker = ImPlotMarker_Circle;
            ImPlot::PlotLine("Expenses", xSeries.data(), expenseSeries.data(),
                             static_cast<int>(expenseSeries.size()), expenseSpec);
            ImPlot::EndPlot();
        }
    }
}