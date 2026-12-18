cmake_minimum_required(VERSION 3.16)

project(PersonalFinanceTracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(SQLite3 REQUIRED)

# Dear ImGui source files
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

set(IMPLOT_DIR ${CMAKE_SOURCE_DIR}/external/implot)

set(IMPLOT_SOURCES
    ${IMPLOT_DIR}/implot.cpp
    ${IMPLOT_DIR}/implot_items.cpp
)

#Backend executable
add_executable(BackendTest
    src/main.cpp
    src/Budget.cpp
    src/MonthlyBill.cpp
    src/Record.cpp
    src/Tracker.cpp
    src/Transaction.cpp
    databases/Database.cpp
)

target_include_directories(BackendTest PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(BackendTest PRIVATE
    SQLite::SQLite3
)


# Project source files (frontend)
add_executable(PersonalFinanceTracker
    src/frontendmain.cpp
    src/Budget.cpp
    src/MonthlyBill.cpp
    src/Record.cpp
    src/Tracker.cpp
    src/Transaction.cpp
    src/AppState.cpp
    src/ui/Dashboard.cpp
    src/ui/TransactionsPage.cpp
    src/ui/BudgetsPage.cpp
    src/ui/BillsPage.cpp
    src/ui/ReportsPage.cpp
    src/ui/MainWindow.cpp
    databases/Database.cpp
    ${IMGUI_SOURCES}
    ${IMPLOT_SOURCES}
)

target_include_directories(PersonalFinanceTracker PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/ui
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${IMPLOT_DIR}
)

target_link_libraries(PersonalFinanceTracker PRIVATE
    glfw
    OpenGL::GL
    SQLite::SQLite3
)