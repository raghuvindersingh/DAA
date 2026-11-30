cmake_minimum_required(VERSION 3.16)
project(RestaurantFlow VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    add_compile_options(/utf-8)
endif()
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Qt 6 is preferred. Qt 5.15 also works.
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_library(restaurant_core STATIC
    src/algorithms.cpp
    src/engine.cpp
)
target_include_directories(restaurant_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(RestaurantFlow WIN32
    src/main.cpp
    src/mainwindow.cpp
    include/mainwindow.hpp
)
target_include_directories(RestaurantFlow PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(RestaurantFlow PRIVATE restaurant_core Qt${QT_VERSION_MAJOR}::Widgets)
# Older Qt5 Windows kits can require the explicit WinMain entry-point helper.
if(WIN32 AND QT_VERSION_MAJOR EQUAL 5 AND TARGET Qt5::WinMain)
    target_link_libraries(RestaurantFlow PRIVATE Qt5::WinMain)
endif()

if(WIN32)
    set_target_properties(RestaurantFlow PROPERTIES OUTPUT_NAME "RestaurantFlow")
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(restaurant_tests tests/test_core.cpp)
    target_link_libraries(restaurant_tests PRIVATE restaurant_core)
    add_test(NAME core_algorithms_and_scenarios COMMAND restaurant_tests)
endif()
