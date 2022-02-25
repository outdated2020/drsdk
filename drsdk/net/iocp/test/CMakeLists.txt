cmake_minimum_required(VERSION 3.5)

project(testIOCP)

#compile parameters
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")
set(CMAKE_CXX_FLAGS_DEBUG "$ENV{CXXFLAGS} -O0 -Wall -g2 -ggdb")  
set(CMAKE_CXX_FLAGS_RELEASE "$ENV{CXXFLAGS} -Os -Wall -s")  

set(CMAKE_INSTALL_PREFIX ${PROJECT_SOURCE_DIR}/install CACHE PATH ${PROJECT_SOURCE_DIR}/cache FORCE)

include_directories(${PROJECT_SOURCE_DIR}/../../../../thirdparty/doctest ${PROJECT_SOURCE_DIR}/../)

set(TEST_MODULE_FILES ${PROJECT_SOURCE_DIR}/../../../../thirdparty/doctest/parts/doctest.cpp)

set(TEST_SRC_FILES
	${TEST_MODULE_FILES}
	testmain.cpp
	../AutoBuffer.cpp
	../PerIoContext.cpp
	../SelectorIOCP.cpp)

add_definitions(-D_WINSOCK_DEPRECATED_NO_WARNINGS)

if(WIN32)
    link_libraries(Ws2_32.lib)
endif()

add_executable(testIOCP ${TEST_SRC_FILES})
