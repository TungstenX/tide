cmake_minimum_required(VERSION 3.16)
project(Tide VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -O2)
endif()

# Include directories
include_directories(include)

# Core library sources
set(TIDE_CORE_SOURCES
    src/Terminal.cpp
    src/BufferManager.cpp
    src/SyntaxHighlighter.cpp
    src/SyntaxChecker.cpp
    src/BuildEngine.cpp
    src/WindowManager.cpp
    src/ConfigManager.cpp
    src/TranslationManager.cpp
    src/TideApp.cpp
)

add_library(tide_core STATIC ${TIDE_CORE_SOURCES})

# Main executable
add_executable(tide src/main.cpp)
target_link_libraries(tide PRIVATE tide_core)

# Tests
enable_testing()

add_executable(test_buffer_manager tests/unit/test_buffer_manager.cpp)
target_link_libraries(test_buffer_manager PRIVATE tide_core)
add_test(NAME BufferManagerTest COMMAND test_buffer_manager)

add_executable(test_syntax_highlighter tests/unit/test_syntax_highlighter.cpp)
target_link_libraries(test_syntax_highlighter PRIVATE tide_core)
add_test(NAME SyntaxHighlighterTest COMMAND test_syntax_highlighter)

add_executable(test_syntax_checker tests/unit/test_syntax_checker.cpp)
target_link_libraries(test_syntax_checker PRIVATE tide_core)
add_test(NAME SyntaxCheckerTest COMMAND test_syntax_checker)

add_executable(test_build_engine tests/unit/test_build_engine.cpp)
target_link_libraries(test_build_engine PRIVATE tide_core)
add_test(NAME BuildEngineTest COMMAND test_build_engine)

add_executable(test_config_manager tests/unit/test_config_manager.cpp)
target_link_libraries(test_config_manager PRIVATE tide_core)
add_test(NAME ConfigManagerTest COMMAND test_config_manager)

add_executable(test_translation_manager tests/unit/test_translation_manager.cpp)
target_link_libraries(test_translation_manager PRIVATE tide_core)
add_test(NAME TranslationManagerTest COMMAND test_translation_manager)

add_executable(test_tide_e2e_harness tests/e2e/test_tide_e2e_harness.cpp)
target_link_libraries(test_tide_e2e_harness PRIVATE tide_core)
add_test(NAME E2EHarnessTest COMMAND test_tide_e2e_harness)
