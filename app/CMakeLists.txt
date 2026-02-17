cmake_minimum_required(VERSION 3.16)
project(eth-t1-tester VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 (fallback to Qt5)
find_package(Qt6 COMPONENTS Widgets Charts QUIET)
if(NOT Qt6_FOUND)
    find_package(Qt5 5.15 COMPONENTS Widgets Charts REQUIRED)
    set(QT_VERSION_MAJOR 5)
else()
    set(QT_VERSION_MAJOR 6)
endif()

# Source files
set(APP_SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/connectionwidget.cpp
    src/testwidget.cpp
    src/statswidget.cpp
    src/logwidget.cpp
    src/eth_t1_wrapper.cpp
    src/chartview.cpp
)

set(APP_HEADERS
    src/mainwindow.h
    src/connectionwidget.h
    src/testwidget.h
    src/statswidget.h
    src/logwidget.h
    src/eth_t1_wrapper.h
    src/chartview.h
)

set(APP_RESOURCES
    resources/resources.qrc
)

# Create executable
add_executable(eth-t1-tester
    ${APP_SOURCES}
    ${APP_HEADERS}
    ${APP_RESOURCES}
)

# Include directories
target_include_directories(eth-t1-tester PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../core/include
)

# Link libraries
target_link_libraries(eth-t1-tester PRIVATE
    Qt::Widgets
    Qt::Charts
)

# Link core library
target_link_directories(eth-t1-tester PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../core/build
)

# Platform-specific linking
if(WIN32)
    target_link_libraries(eth-t1-tester PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../core/build/eth-t1.lib
    )
    # Copy DLL to output directory
    add_custom_command(TARGET eth-t1-tester POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/../core/build/eth-t1.dll
        $<TARGET_FILE_DIR:eth-t1-tester>
    )
elseif(APPLE)
    target_link_libraries(eth-t1-tester PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../core/build/libeth-t1.dylib
    )
else()
    target_link_libraries(eth-t1-tester PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../core/build/libeth-t1.so
    )
endif()

# Set application properties
set_target_properties(eth-t1-tester PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/resources/Info.plist.in
)

# Install
install(TARGETS eth-t1-tester
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
)
