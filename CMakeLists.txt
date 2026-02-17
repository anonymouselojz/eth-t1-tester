cmake_minimum_required(VERSION 3.16)
project(eth-t1-tester-suite VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_CORE "Build core library" ON)
option(BUILD_APP "Build Qt application" ON)
option(BUILD_TESTS "Build tests" OFF)

# Core library
if(BUILD_CORE)
    add_subdirectory(core)
endif()

# Qt Application
if(BUILD_APP)
    add_subdirectory(app)
endif()

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
