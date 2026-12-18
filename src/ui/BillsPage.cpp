#include "BillsPage.h"
#include "AppState.h"
#include "MonthlyBill.h"
#include "imgui.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {
double amount = 0.0;
int dayDue = 1;
bool paid = false;
char description[128] = "";
char category[64] = "";
char statusText[128] = "";

double editAmount = 0.0;
int editDayDue = 1;
bool editPaid = false;
char editDescription[128] = "";
char editCategory[64] = "";
int editingId = -1;
}

void ShowBillsPage() {
    Tracker& tracker = AppState::GetTracker();
    Database* database = AppState::GetDatabase();

    ImGui::Text("Monthly Bills");
    ImGui::Separator();
    ImGui::Text("Add Bill");

    ImGui::SetNextItemWidth(150.0f);
    ImGui::InputDouble("Amount##bill", &amount, 10.0, 100.0, "%.2f");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(100.0f);
    ImGui::InputInt("Day Due##bill", &dayDue);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(160.0f);
    ImGui::InputText("Category##bill", category, sizeof(category));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(220.0f);
    ImGui::InputText("Description##bill", description, sizeof(description));
    ImGui::SameLine();
    ImGui::Checkbox("Paid##bill", &paid);

    if (ImGui::Button("Add Bill")) {
        if (amount <= 0.0) {
            std::snprintf(statusText, sizeof(statusText), "Amount must be greater than zero.");
        } else if (dayDue < 1 || dayDue > 31) {
            std::snprintf(statusText, sizeof(statusText), "Day due must be between 1 and 31.");
        } else if (category[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Category is required.");
        } else {
            MonthlyBill bill(amount, description[0] ? description : "Monthly Bill",
                             dayDue, category, paid);
            if (tracker.addMonthlyBill(bill)) {
                if (database) database->insertBill(bill);
                std::snprintf(statusText, sizeof(statusText), "Bill added.");
                amount = 0.0;
                dayDue = 1;
                paid = false;
                description[0] = '\0';
                category[0] = '\0';
            }
        }
    }
    if (statusText[0]) {
        ImGui::SameLine();
        ImGui::TextUnformatted(statusText);
    }

    ImGui::Spacing();
    ImGui::Separator();

    std::vector<MonthlyBill> bills;
    for (const auto& entry : tracker.getBills()) bills.push_back(entry.second);
    std::sort(bills.begin(), bills.end(),
              [](const MonthlyBill& a, const MonthlyBill& b) {
                  if (a.getDue() == b.getDue()) return a.getId() > b.getId();
                  return a.getDue() < b.getDue();
              });

    if (ImGui::BeginTable("BillsTable", 7,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY,
                          ImVec2(0.0f, 360.0f))) {
        ImGui::TableSetupColumn("Day", ImGuiTableColumnFlags_WidthFixed, 70.0f);
        ImGui::TableSetupColumn("Description", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthFixed, 140.0f);
        ImGui::TableSetupColumn("Amount", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthFixed, 90.0f);
        ImGui::TableSetupColumn("Edit", ImGuiTableColumnFlags_WidthFixed, 55.0f);
        ImGui::TableSetupColumn("Delete", ImGuiTableColumnFlags_WidthFixed, 65.0f);
        ImGui::TableHeadersRow();

        for (const MonthlyBill& bill : bills) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::Text("%d", bill.getDue());
            ImGui::TableSetColumnIndex(1); ImGui::TextUnformatted(bill.getDescription().c_str());
            ImGui::TableSetColumnIndex(2); ImGui::TextUnformatted(bill.getCategory().c_str());
            ImGui::TableSetColumnIndex(3); ImGui::Text("$%.2f", bill.getAmount());
            ImGui::TableSetColumnIndex(4);
            ImGui::TextColored(bill.isPaid()
                                   ? ImVec4(0.35f, 0.85f, 0.45f, 1.0f)
                                   : ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                               bill.isPaid() ? "Paid" : "Unpaid");

            ImGui::TableSetColumnIndex(5);
            ImGui::PushID(bill.getId());
            if (ImGui::SmallButton("Edit")) {
                editingId = bill.getId();
                editAmount = bill.getAmount();
                editDayDue = bill.getDue();
                editPaid = bill.isPaid();
                std::snprintf(editDescription, sizeof(editDescription), "%s", bill.getDescription().c_str());
                std::snprintf(editCategory, sizeof(editCategory), "%s", bill.getCategory().c_str());
                ImGui::OpenPopup("Edit Bill");
            }
            ImGui::TableSetColumnIndex(6);
            if (ImGui::SmallButton("Delete")) {
                if (tracker.deleteMonthlyBill(bill.getId())) {
                    if (database) database->deleteBill(bill.getId());
                    std::snprintf(statusText, sizeof(statusText), "Bill deleted.");
                }
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (bills.empty()) ImGui::TextDisabled("No bills added yet.");

    if (ImGui::BeginPopupModal("Edit Bill", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::InputDouble("Amount##editbill", &editAmount, 10.0, 100.0, "%.2f");
        ImGui::InputInt("Day Due##editbill", &editDayDue);
        ImGui::InputText("Category##editbill", editCategory, sizeof(editCategory));
        ImGui::InputText("Description##editbill", editDescription, sizeof(editDescription));
        ImGui::Checkbox("Paid##editbill", &editPaid);
        if (ImGui::Button("Save")) {
            if (editAmount <= 0.0 || editDayDue < 1 || editDayDue > 31 ||
                editCategory[0] == '\0') {
                std::snprintf(statusText, sizeof(statusText), "Enter a valid amount, day, and category.");
            } else {
                MonthlyBill updated(editingId, editAmount, editDescription,
                                    editDayDue, editCategory, editPaid);
                if (tracker.editMonthlyBill(editingId, updated)) {
                    if (database) database->editBill(editingId, updated);
                    std::snprintf(statusText, sizeof(statusText), "Bill updated.");
                }
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}