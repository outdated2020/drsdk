cmake_minimum_required(VERSION 3.8)

project(testIOCP)

#compile parameters
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
set(GCC_COMPLIER_LESS_VERSION 7.3.1)
	if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS ${GCC_COMPLIER_LESS_VERSION})
		message(FATAL_ERROR "need compiler version required ${GCC_COMPLIER_LESS_VERSION} or later, cur:" ${CMAKE_CXX_COMPILER_VERSION})
	endif() 
else()
	#vs2017
	set(MSVC_COMPLIER_LESS_VERSION 1911)
	if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS ${MSVC_COMPLIER_LESS_VERSION})
		message(FATAL_ERROR "need compiler version required ${MSVC_COMPLIER_LESS_VERSION} or later, cur:" ${CMAKE_CXX_COMPILER_VERSION})
	endif() 
endif()
set(CMAKE_CXX_STANDARD 17)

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
