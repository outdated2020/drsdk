cmake_minimum_required(VERSION 3.1.0)

project(demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP /DNOMINMAX")

if(CMAKE_VERSION VERSION_LESS "3.7.0")
    set(CMAKE_INCLUDE_CURRENT_DIR ON)
endif()

if(WIN32)
  set(CMAKE_WIN32_EXECUTABLE ON)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
endif()

find_package(Qt6 COMPONENTS Widgets PrintSupport REQUIRED)
message(warning "Qt6_FOUND="${Qt6_FOUND})
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets PrintSupport REQUIRED)
endif()

set(THIRDPARTY_ROOT_DIR ${PROJECT_SOURCE_DIR}/../thirdparty)

set(DEMO_SRC_FILES 
    mainwindow.ui
    mainwindow.cpp
    main.cpp
    ${THIRDPARTY_ROOT_DIR}/qcustomplot/qcustomplot.cpp
)

set(CMAKE_INSTALL_PREFIX ${PROJECT_SOURCE_DIR}/install CACHE PATH ${PROJECT_SOURCE_DIR}/cache FORCE)

add_executable(demo ${DEMO_SRC_FILES})

target_include_directories(demo PRIVATE ${PROJECT_BINARY_DIR}/../../drsdk/interface/inc)
target_include_directories(demo PRIVATE ${THIRDPARTY_ROOT_DIR}/qcustomplot)

target_link_directories(demo PRIVATE ${PROJECT_SOURCE_DIR}/../build/install/lib)

if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    target_link_libraries(demo Qt::Widgets Qt::PrintSupport drsdk ssl)
else()
    target_link_libraries(demo Qt::Widgets Qt::PrintSupport drsdk)
endif()

target_include_directories(demo PRIVATE "${CMAKE_BINARY_DIR}/demo_autogen/include_Debug")

INSTALL(TARGETS demo
    RUNTIME DESTINATION bin/${CMAKE_BUILD_TYPE})