cmake_minimum_required(VERSION 3.16)

project(PersonalFinanceTracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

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

# Project source files
add_executable(PersonalFinanceTracker
    src/main.cpp
    src/Budget.cpp
    src/MonthlyBill.cpp
    src/Record.cpp
    src/Tracker.cpp
    src/Transaction.cpp
    ${IMGUI_SOURCES}
)

target_include_directories(PersonalFinanceTracker PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(PersonalFinanceTracker PRIVATE
    glfw
    OpenGL::GL
)