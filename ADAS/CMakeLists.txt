
cmake_minimum_required(VERSION 3.20)

project(ADAS_Platform VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ==============================
# ADAS CORE LIBRARY
# ==============================

add_library(adas_core

    src/sensors/RadarSimulator.cpp

    src/applications/FCW.cpp

    src/managers/SensorManager.cpp

    src/managers/ApplicationManager.cpp

    src/services/Logger.cpp

    src/services/ConfigManager.cpp

)

target_include_directories(adas_core
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# ==============================
# MAIN ADAS APPLICATION
# ==============================

add_executable(adas_app

    src/main.cpp

)

target_link_libraries(adas_app
    PRIVATE adas_core
)

# Run from project root so config/adas_config.json is found
set_property(TARGET adas_app PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)

# ==============================
# UNIT TESTS
# ==============================

enable_testing()

add_executable(adas_tests

    tests/test_fcw.cpp

)

target_link_libraries(adas_tests
    PRIVATE adas_core
)

add_test(
    NAME FCW_Tests
    COMMAND adas_tests
)
