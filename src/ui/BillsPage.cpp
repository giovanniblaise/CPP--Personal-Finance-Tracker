#include "BillsPage.h"
#include "AppState.h"
#include "MonthlyBill.h"
#include "AppCategories.h"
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
int categoryPreset = kPresetCategoryCount - 1;
char statusText[128] = "";

double editAmount = 0.0;
int editDayDue = 1;
bool editPaid = false;
char editDescription[128] = "";
char editCategory[64] = "";
int editingId = -1;
int editCategoryPreset = kPresetCategoryCount - 1;

const char* BillCategory(int preset, char* custom) {
    if (preset >= 0 && preset < kPresetCategoryCount &&
        preset != kPresetCategoryCount - 1) {
        return kPresetCategories[preset];
    }
    return custom;
}
}

void ShowBillsPage() {
    Tracker& tracker = AppState::GetTracker();
    Database* database = AppState::GetDatabase();

    ImGui::Text("Monthly Bills");
    ImGui::Separator();
    ImGui::Text("Add Bill");

    if (ImGui::BeginTable("CreateBillFields", 2,
                          ImGuiTableFlags_SizingFixedFit)) {
        ImGui::TableSetupColumn("Field", ImGuiTableColumnFlags_WidthFixed, 110.0f);
        ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Amount");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputDouble("##createBillAmount", &amount, 10.0, 100.0, "%.2f");
        if (amount < 0.0) amount = 0.0;

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Day Due");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::InputInt("##createBillDayDue", &dayDue);

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Category");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(180.0f);
        ImGui::Combo("##createBillCategory", &categoryPreset,
                     kPresetCategories, kPresetCategoryCount);
        if (categoryPreset == kPresetCategoryCount - 1) {
            ImGui::SameLine();
            ImGui::SetNextItemWidth(180.0f);
            ImGui::InputText("##createBillCustomCategory", category,
                             sizeof(category));
        }

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Description");
        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(260.0f);
        ImGui::InputText("##createBillDescription", description,
                         sizeof(description));

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted("Status");
        ImGui::TableSetColumnIndex(1);
        ImGui::Checkbox("Paid##createBillPaid", &paid);
        ImGui::EndTable();
    }

    if (ImGui::Button("Add Bill")) {
        if (amount <= 0.0) {
            std::snprintf(statusText, sizeof(statusText), "Amount must be greater than zero.");
        } else if (dayDue < 1 || dayDue > 31) {
            std::snprintf(statusText, sizeof(statusText), "Day due must be between 1 and 31.");
        } else if (BillCategory(categoryPreset, category)[0] == '\0') {
            std::snprintf(statusText, sizeof(statusText), "Category is required.");
        } else {
            MonthlyBill bill(amount, description[0] ? description : "Monthly Bill",
                             dayDue, BillCategory(categoryPreset, category), paid);
            if (tracker.addMonthlyBill(bill)) {
                if (database && !database->insertBill(bill)) {
                    tracker.deleteMonthlyBill(bill.getId());
                    std::snprintf(statusText, sizeof(statusText), "Could not save bill to database.");
                } else {
                    std::snprintf(statusText, sizeof(statusText), "Bill added.");
                    amount = 0.0;
                    dayDue = 1;
                    paid = false;
                    description[0] = '\0';
                    category[0] = '\0';
                }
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
            ImGui::PushID(bill.getId());

            ImGui::TableSetColumnIndex(0);
            if (editingId == bill.getId()) {
                ImGui::SetNextItemWidth(65.0f);
                ImGui::InputInt("##billTableDay", &editDayDue);
            } else {
                ImGui::Text("%d", bill.getDue());
            }

            ImGui::TableSetColumnIndex(1);
            if (editingId == bill.getId()) {
                ImGui::SetNextItemWidth(-1.0f);
                ImGui::InputText("##billTableDescription", editDescription,
                                 sizeof(editDescription));
            } else {
                ImGui::TextUnformatted(bill.getDescription().c_str());
            }

            ImGui::TableSetColumnIndex(2);
            if (editingId == bill.getId()) {
                ImGui::SetNextItemWidth(130.0f);
                ImGui::Combo("##billTableCategory", &editCategoryPreset,
                             kPresetCategories, kPresetCategoryCount);
                if (editCategoryPreset == kPresetCategoryCount - 1) {
                    ImGui::SetNextItemWidth(130.0f);
                    ImGui::InputText("##billTableCustomCategory", editCategory,
                                     sizeof(editCategory));
                }
            } else {
                ImGui::TextUnformatted(bill.getCategory().c_str());
            }

            ImGui::TableSetColumnIndex(3);
            if (editingId == bill.getId()) {
                ImGui::SetNextItemWidth(95.0f);
                ImGui::InputDouble("##billTableAmount", &editAmount, 10.0, 100.0, "%.2f");
                if (editAmount < 0.0) editAmount = 0.0;
            } else {
                ImGui::Text("$%.2f", bill.getAmount());
            }

            ImGui::TableSetColumnIndex(4);
            if (editingId == bill.getId()) {
                ImGui::Checkbox("##billTablePaid", &editPaid);
            } else {
                ImGui::TextColored(bill.isPaid()
                                       ? ImVec4(0.35f, 0.85f, 0.45f, 1.0f)
                                       : ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                                   bill.isPaid() ? "Paid" : "Unpaid");
            }

            ImGui::TableSetColumnIndex(5);
            if (editingId == bill.getId()) {
                if (ImGui::SmallButton("Save")) {
                    if (editAmount <= 0.0 || editDayDue < 1 || editDayDue > 31 ||
                        BillCategory(editCategoryPreset, editCategory)[0] == '\0') {
                        std::snprintf(statusText, sizeof(statusText),
                                      "Enter a valid amount, day, and category.");
                    } else {
                        MonthlyBill updated(
                            editingId, editAmount, editDescription,
                            editDayDue,
                            BillCategory(editCategoryPreset, editCategory),
                            editPaid);
                        if (database && !database->editBill(editingId, updated)) {
                            std::snprintf(statusText, sizeof(statusText),
                                          "Could not update bill in database.");
                        } else if (tracker.editMonthlyBill(editingId, updated)) {
                            std::snprintf(statusText, sizeof(statusText),
                                          "Bill updated.");
                            editingId = -1;
                        }
                    }
                }
                if (ImGui::SmallButton("Cancel")) editingId = -1;
            } else if (ImGui::SmallButton("Edit")) {
                editingId = bill.getId();
                editAmount = bill.getAmount();
                editDayDue = bill.getDue();
                editPaid = bill.isPaid();
                std::snprintf(editDescription, sizeof(editDescription), "%s", bill.getDescription().c_str());
                std::snprintf(editCategory, sizeof(editCategory), "%s", bill.getCategory().c_str());
                editCategoryPreset = kPresetCategoryCount - 1;
                for (int i = 0; i < kPresetCategoryCount; ++i) {
                    if (bill.getCategory() == kPresetCategories[i]) {
                        editCategoryPreset = i;
                        editCategory[0] = '\0';
                        break;
                    }
                }
            }
            ImGui::TableSetColumnIndex(6);
            if (ImGui::SmallButton("Delete")) {
                if (database && !database->deleteBill(bill.getId())) {
                    std::snprintf(statusText, sizeof(statusText),
                                  "Could not delete bill in database.");
                } else if (tracker.deleteMonthlyBill(bill.getId())) {
                    std::snprintf(statusText, sizeof(statusText),
                                  "Bill deleted.");
                }
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (bills.empty()) ImGui::TextDisabled("No bills added yet.");

}