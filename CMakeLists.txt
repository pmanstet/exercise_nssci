cmake_minimum_required(VERSION 3.20)

# define project metadata

    project(exercise_template_cpp
        LANGUAGES C CXX
        DESCRIPTION "exercise_template_cpp")

# setting required language standards

    set(CMAKE_C_STANDARD 23)
    set(CMAKE_C_STANDARD_REQUIRED ON)
    set(CMAKE_C_EXTENSIONS OFF)

    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)

# misc common settings

    set_property(GLOBAL PROPERTY CTEST_TARGETS_ADDED 1)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

    option(BUILD_TESTING "enable testing with ctest" ON)
    include(CTest)

# find math library and link to all targets

    find_library(MATH_LIBRARY m)

# get/setup dependencies

    include_directories(include)

# C targets

# CXX targets

    find_package(Python 3.13 COMPONENTS Interpreter Development.Module REQUIRED)
    set(NB_USE_SUBMODULE_DEPS False) 
    find_package(nanobind CONFIG REQUIRED HINTS ext/nanobind/cmake)
    nanobind_add_module(demo src/bind.cpp)
    add_test(NAME bind COMMAND python -c "import demo; demo.add(1,2)" WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})    
    
    add_executable(perf_icache src/perf_icache.cpp)
    add_test(NAME perf_icache COMMAND perf_icache WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})    

    add_executable(perf_layout src/perf_layout.cpp)
    add_test(NAME perf_layout COMMAND perf_layout WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})    
