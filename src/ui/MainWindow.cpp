#include "MainWindow.h"

#include "Dashboard.h"
#include "TransactionsPage.h"
#include "BudgetsPage.h"
#include "BillsPage.h"
#include "ReportsPage.h"

#include "imgui.h"

enum class Page {
    Dashboard,
    Transactions,
    Budgets,
    Bills,
    Reports
};

void ShowMainWindow() {

    static Page currentPage = Page::Dashboard;

    // Main window
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

    ImGui::Begin("Personal Finance Tracker",
                 nullptr,
                 ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoCollapse |
                 ImGuiWindowFlags_NoTitleBar);

    // Sidebar
    ImGui::BeginChild("Sidebar", ImVec2(200, 0), true);

    ImGui::Spacing();
    ImGui::Text("FINANCE TRACKER");
    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::Button("Dashboard", ImVec2(-1, 40)))
        currentPage = Page::Dashboard;

    if (ImGui::Button("Transactions", ImVec2(-1, 40)))
        currentPage = Page::Transactions;

    if (ImGui::Button("Budgets", ImVec2(-1, 40)))
        currentPage = Page::Budgets;

    if (ImGui::Button("Monthly Bills", ImVec2(-1, 40)))
        currentPage = Page::Bills;

    if (ImGui::Button("Reports", ImVec2(-1, 40)))
        currentPage = Page::Reports;

    ImGui::EndChild();

    ImGui::SameLine();

    // Main content
    ImGui::BeginChild("MainContent", ImVec2(0, 0), true);

    switch (currentPage) {

        case Page::Dashboard:
            ShowDashboard();
            break;

        case Page::Transactions:
            ShowTransactionsPage();
            break;

        case Page::Budgets:
            ShowBudgetsPage();
            break;

        case Page::Bills:
            ShowBillsPage();
            break;

        case Page::Reports:
            ShowReportsPage();
            break;
    }

    ImGui::EndChild();

    ImGui::End();
}