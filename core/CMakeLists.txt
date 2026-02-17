cmake_minimum_required(VERSION 3.16)
project(eth-t1-core VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Source files
set(CORE_SOURCES
    src/eth_t1_core.c
)

# Header files
set(CORE_HEADERS
    include/eth_t1_api.h
)

# Platform-specific settings
if(WIN32)
    add_definitions(-DETH_T1_EXPORTS)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

# Create shared library
add_library(eth-t1-core SHARED ${CORE_SOURCES} ${CORE_HEADERS})

target_include_directories(eth-t1-core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(eth-t1-core PRIVATE ws2_32)
else()
    target_link_libraries(eth-t1-core PRIVATE pthread m)
endif()

# Set library output name
set_target_properties(eth-t1-core PROPERTIES
    OUTPUT_NAME "eth-t1"
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

# Install targets
install(TARGETS eth-t1-core
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(FILES ${CORE_HEADERS} DESTINATION include)

# Tests
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    add_subdirectory(../tests tests)
endif()
