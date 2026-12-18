#include "ReportsPage.h"
#include "AppState.h"
#include "imgui.h"
#include "implot.h"

#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <algorithm>
#include <utility>
#include <string>
#include <vector>

namespace {
char reportMonth[8] = "";

std::string ShiftMonth(const std::string& month, int offset) {
    if (month.size() != 7 || month[4] != '-') return month;
    int year = std::atoi(month.substr(0, 4).c_str());
    int mon = std::atoi(month.substr(5, 2).c_str());
    int absolute = year * 12 + (mon - 1) + offset;
    year = absolute / 12;
    mon = absolute % 12 + 1;
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d", year, mon);
    return std::string(buffer);
}

std::string MonthLabel(const std::string& month) {
    if (month.size() != 7) return month;
    static const char* names[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    int mon = std::atoi(month.substr(5, 2).c_str());
    if (mon < 1 || mon > 12) return month;
    return std::string(names[mon - 1]) + " " + month.substr(0, 4);
}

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
    ImGui::Text("Income and Expenses Over Time");

    std::vector<std::string> reportMonths;
    std::vector<double> reportIncomes;
    std::vector<double> reportExpenses;
    for (int offset = -3; offset <= 3; ++offset) {
        std::string dateMonth = ShiftMonth(month, offset);
        reportMonths.push_back(MonthLabel(dateMonth));
        reportIncomes.push_back(tracker.monthlyIncome(dateMonth));
        reportExpenses.push_back(tracker.monthlyExpenses(dateMonth));
    }

    if (ImPlot::BeginPlot("##ReportsMonthlyIncomeExpenses", ImVec2(-1, 260),
                          ImPlotFlags_NoInputs |
                          ImPlotFlags_NoMenus |
                          ImPlotFlags_NoMouseText |
                          ImPlotFlags_NoBoxSelect)) {
        std::vector<const char*> reportLabels;
        for (const std::string& label : reportMonths) {
            reportLabels.push_back(label.c_str());
        }
        ImPlot::SetupAxes("Month", "Amount ($)",
                          ImPlotAxisFlags_Lock,
                          ImPlotAxisFlags_Lock);
        ImPlot::SetupAxisTicks(ImAxis_X1, 0.0, 6.0, 7,
                               reportLabels.data());

        double yMax = 1.0;
        for (double value : reportIncomes) yMax = std::max(yMax, value);
        for (double value : reportExpenses) yMax = std::max(yMax, value);
        yMax *= 1.15;
        ImPlot::SetupAxesLimits(-0.25, 6.25, 0.0, yMax, ImPlotCond_Always);

        std::vector<double> xSeries;
        for (std::size_t i = 0; i < reportMonths.size(); ++i) {
            xSeries.push_back(static_cast<double>(i));
        }
        ImPlotSpec incomeSpec;
        incomeSpec.Marker = ImPlotMarker_Circle;
        ImPlot::PlotLine("Income", xSeries.data(), reportIncomes.data(),
                         static_cast<int>(reportIncomes.size()), incomeSpec);

        ImPlotSpec expenseSpec;
        expenseSpec.LineColor = ImVec4(0.95f, 0.35f, 0.35f, 1.0f);
        expenseSpec.FillColor = ImVec4(0.95f, 0.35f, 0.35f, 1.0f);
        expenseSpec.Marker = ImPlotMarker_Circle;
        ImPlot::PlotLine("Expenses", xSeries.data(), reportExpenses.data(),
                         static_cast<int>(reportExpenses.size()), expenseSpec);
        ImPlot::EndPlot();
    }

    ImGui::Spacing();
    ImGui::Text("Income and Expenses by Month");

    std::vector<std::string> monthLabels;
    std::vector<double> monthlyIncomes;
    std::vector<double> monthlyExpenses;
    for (int offset = -3; offset <= 3; ++offset) {
        std::string dateMonth = ShiftMonth(month, offset);
        monthLabels.push_back(MonthLabel(dateMonth));
        monthlyIncomes.push_back(tracker.monthlyIncome(dateMonth));
        monthlyExpenses.push_back(tracker.monthlyExpenses(dateMonth));
    }

    if (ImPlot::BeginPlot("Monthly Income and Expenses", ImVec2(-1, 220),
                          ImPlotFlags_NoInputs |
                          ImPlotFlags_NoMenus |
                          ImPlotFlags_NoMouseText |
                          ImPlotFlags_NoBoxSelect)) {
        std::vector<const char*> labels;
        for (const std::string& label : monthLabels) labels.push_back(label.c_str());

        ImPlot::SetupAxes("Month", "Amount ($)",
                          ImPlotAxisFlags_Lock,
                          ImPlotAxisFlags_Lock);
        ImPlot::SetupAxisTicks(ImAxis_X1, 0.0, 6.0, 7, labels.data());

        double yMax = 1.0;
        for (double value : monthlyIncomes) yMax = std::max(yMax, value);
        for (double value : monthlyExpenses) yMax = std::max(yMax, value);
        yMax *= 1.15;
        ImPlot::SetupAxesLimits(-0.75, 6.75, 0.0, yMax, ImPlotCond_Always);

        ImU32 incomeColors[7];
        ImU32 expenseColors[7];
        for (int i = 0; i < 7; ++i) {
            ImVec4 incomeColor = i == 3
                ? ImVec4(0.20f, 0.75f, 0.40f, 1.0f)
                : ImVec4(0.35f, 0.55f, 0.95f, 1.0f);
            ImVec4 expenseColor = i == 3
                ? ImVec4(0.95f, 0.65f, 0.25f, 1.0f)
                : ImVec4(0.95f, 0.35f, 0.35f, 1.0f);
            incomeColors[i] = ImGui::ColorConvertFloat4ToU32(incomeColor);
            expenseColors[i] = ImGui::ColorConvertFloat4ToU32(expenseColor);
        }
        ImPlotSpec incomeSpec;
        incomeSpec.FillColors = incomeColors;
        ImPlot::PlotBars("Income", monthlyIncomes.data(), 7, 0.32, -0.16,
                         incomeSpec);
        ImPlotSpec expenseSpec;
        expenseSpec.FillColors = expenseColors;
        ImPlot::PlotBars("Expenses", monthlyExpenses.data(), 7, 0.32, 0.16,
                         expenseSpec);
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

        if (ImPlot::BeginPlot("Category Spending", ImVec2(-1, 260),
                              ImPlotFlags_NoInputs |
                              ImPlotFlags_NoMenus |
                              ImPlotFlags_NoMouseText |
                              ImPlotFlags_NoBoxSelect)) {
            ImPlot::SetupAxes("Category", "Amount ($)",
                              ImPlotAxisFlags_Lock,
                              ImPlotAxisFlags_Lock);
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
            double yMax = 1.0;
            for (double value : values) yMax = std::max(yMax, value);
            yMax *= 1.15;
            ImPlot::SetupAxesLimits(-0.75,
                                    static_cast<double>(categoryNames.size()) - 0.25,
                                    0.0, yMax, ImPlotCond_Always);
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

    ImGui::Spacing();
    ImGui::Text("Highest Expense Category");
    if (spending.empty()) {
        ImGui::BeginChild("HighestExpenseCategory", ImVec2(-1, 80),
                          true);
        ImGui::TextDisabled("No expenses recorded for this month.");
        ImGui::EndChild();
    } else {
        std::string topCategory;
        double topAmount = 0.0;
        for (const auto& entry : spending) {
            if (entry.second > topAmount) {
                topCategory = entry.first;
                topAmount = entry.second;
            }
        }

        std::string topExpenseDescription;
        double topExpenseAmount = 0.0;
        for (const auto& entry : tracker.getTransactions()) {
            const Transaction& transaction = entry.second;
            if (transaction.getDate().substr(0, 7) == month &&
                transaction.getType() == "Expense" &&
                transaction.getAmount() > topExpenseAmount) {
                topExpenseAmount = transaction.getAmount();
                topExpenseDescription = transaction.getDescription();
            }
        }

        ImGui::BeginChild("HighestExpenseCategory", ImVec2(-1, 110), true);
        ImGui::Text("Highest expense category:");
        ImGui::TextColored(ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                           "%s  $%.2f", topCategory.c_str(), topAmount);
        ImGui::Separator();
        ImGui::Text("Highest single expense:");
        ImGui::TextColored(ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                           "%s  $%.2f",
                           topExpenseDescription.empty()
                               ? "Unknown"
                               : topExpenseDescription.c_str(),
                           topExpenseAmount);
        ImGui::EndChild();
    }
}