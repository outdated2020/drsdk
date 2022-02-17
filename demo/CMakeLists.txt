cmake_minimum_required(VERSION 3.5)

project(demo)

include_directories(${PROJECT_SOURCE_DIR}/../build/install/include)

set(DEMO_SRC_FILES demo.cpp)

link_directories(${PROJECT_SOURCE_DIR}/../build/install/lib)

target_link_libraries(drsdk)

add_executable(demo ${DEMO_SRC_FILES})