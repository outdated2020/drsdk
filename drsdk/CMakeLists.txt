cmake_minimum_required(VERSION 3.5)

project(drsdk)

include_directories(interface)

file(GLOB_RECURSE DRSDK_SRC *.cpp)


add_library(drsdk SHARED ${DRSDK_SRC})