cmake_minimum_required(VERSION 3.16)
project(ClampWizSuite LANGUAGES CXX)

# --- ClampWiz (console app) ---
add_executable(ClampWiz clampwiz/main.cpp)
target_link_libraries(ClampWiz PRIVATE user32 dwmapi)
set_target_properties(ClampWiz PROPERTIES
    OUTPUT_NAME "ClampWiz"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# --- ClampWizConfig (GUI app, unicode entry point) ---
add_executable(ClampWizConfig WIN32 clampwiz_config/main.cpp)
target_compile_features(ClampWizConfig PRIVATE cxx_std_17)
target_compile_options(ClampWizConfig PRIVATE -Wall -Wextra -municode)
target_link_options(ClampWizConfig PRIVATE -municode -mwindows)
target_link_libraries(ClampWizConfig PRIVATE user32 gdi32)
set_target_properties(ClampWizConfig PROPERTIES
    OUTPUT_NAME "ClampWizConfig"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)