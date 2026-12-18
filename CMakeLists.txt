cmake_minimum_required(VERSION 3.20)

set(CMAKE_OSX_ARCHITECTURES arm64 CACHE STRING "")

project(AArch3 VERSION 0.1.0 LANGUAGES CXX)

if(NOT APPLE)
    message(FATAL_ERROR "AArch3 needs macOS: the engine relies on Mach APIs.")
endif()


option(AARCH3_BUILD_TESTS "Build the unit tests" ON)
option(AARCH3_TESTS_GATE "Refuse to build the deliverables unless every test passes" ON)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()


set(NATIVE_OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/framework/_native)
set(INJECT_OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/framework/_inject)


include(FetchContent)

FetchContent_Declare(
    spdlog
    URL https://github.com/gabime/spdlog/archive/refs/tags/v1.17.0.tar.gz
)

FetchContent_MakeAvailable(spdlog)

if(AARCH3_BUILD_TESTS)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
    )

    FetchContent_MakeAvailable(googletest)
endif()

set(Python_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.venv CACHE PATH "")
find_package(Python 3.9 COMPONENTS Interpreter Development.Module REQUIRED)

execute_process(
    COMMAND ${Python_EXECUTABLE} -m pybind11 --cmakedir
    OUTPUT_VARIABLE pybind11_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
    COMMAND_ERROR_IS_FATAL ANY
)
find_package(pybind11 CONFIG REQUIRED)


add_library(cheat_core STATIC
    engine/class/CHEAT.cpp
    engine/BITCH_AND_MONEY.cpp
    engine/GESUNDHEIT.cpp
    engine/GUNSGUNSGUNS.cpp
    engine/TORTOISE.cpp
)

target_include_directories(cheat_core PUBLIC
    engine
    engine/class
)

target_link_libraries(cheat_core PUBLIC spdlog::spdlog)


function(add_native_module name binding_source)
    pybind11_add_module(${name} MODULE ${binding_source})

    target_link_libraries(${name} PRIVATE cheat_core)

    set_target_properties(${name} PROPERTIES
        PREFIX ""
        SUFFIX ".so"
        LIBRARY_OUTPUT_DIRECTORY ${NATIVE_OUTPUT_DIR}
    )
endfunction()

add_native_module(BITCHANDMONEY engine/bindings/BITCH_AND_MONEY_binding.cpp)
add_native_module(GESUNDHEIT engine/bindings/GESUNDHEIT_Binding.cpp)
add_native_module(GUNSGUNSGUNS engine/bindings/GUNSGUNSGUNS_Binding.cpp)
add_native_module(TORTOISE engine/bindings/TORTOISE_Bindings.cpp)


add_library(GIVEUSATANK SHARED
    engine/GIVEUSATANK.cpp
    engine/class/Server.cpp
)

target_include_directories(GIVEUSATANK PRIVATE engine)

target_link_libraries(GIVEUSATANK PRIVATE spdlog::spdlog)

set_target_properties(GIVEUSATANK PROPERTIES
    PREFIX ""
    SUFFIX ".dylib"
    LIBRARY_OUTPUT_DIRECTORY ${INJECT_OUTPUT_DIR}
)


if(AARCH3_BUILD_TESTS)
    enable_testing()
    include(GoogleTest)

    add_executable(engine_tests
        engine/test/test_BITCH_AND_MONEY.cpp
        engine/test/test_CHEAT_CPP.cpp
        engine/test/test_GESUNDHEIT.cpp
        engine/test/test_GUNSGUNSGUNS.cpp
        engine/test/test_TORTOISE.cpp
    )

    target_link_libraries(engine_tests PRIVATE cheat_core GTest::gtest_main)

    gtest_discover_tests(engine_tests DISCOVERY_MODE PRE_TEST)
endif()


if(AARCH3_BUILD_TESTS AND AARCH3_TESTS_GATE)
    add_custom_target(run_tests
        COMMAND ${CMAKE_CTEST_COMMAND} --test-dir ${CMAKE_BINARY_DIR} --output-on-failure -C $<CONFIG>
        USES_TERMINAL
    )

    add_dependencies(run_tests engine_tests)

    foreach(deliverable BITCHANDMONEY GESUNDHEIT GUNSGUNSGUNS TORTOISE GIVEUSATANK)
        add_dependencies(${deliverable} run_tests)
    endforeach()
endif()