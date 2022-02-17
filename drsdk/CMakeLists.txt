cmake_minimum_required(VERSION 3.5)

#compile parameters
set(CMAKE_CXX_STANDARD 11)

project(drsdk)

option(DRSDK_EXPORT "drsdk export" ON)

include_directories(interface)
include_directories(interface/inc)
include_directories(decoder)
include_directories(decoder/SwDecoder)
include_directories(reader)
include_directories(render)
include_directories(unit)
include_directories(helper)
include_directories(manager)
include_directories(foundation)

#thirdparty library
include_directories(${PROJECT_SOURCE_DIR}/../thirdparty/${CMAKE_SYSTEM_NAME}/ffmpeg/include)
include_directories(${PROJECT_SOURCE_DIR}/../thirdparty/glad/include)

set(DRSDK_FLAD_SRC 
    ${PROJECT_SOURCE_DIR}/../thirdparty/glad/src/glad.c)

set(DRSDK_INTERFACE_SRC_FILES
    interface/DRSDKImpl.cpp
    interface/DRPlayerImpl.cpp
)

set(DRSDK_READER_SRC_FILES

)

set(DRSDK_FOUNDATION_SRC_FILES
    foundation/DRGraph.cpp
)

set(DRSDK_UNIT_SRC_FILES
    unit/DRBaseUnit.cpp
)

set(DRSDK_DEMUX_SRC_FILES
    reader/DRFFmpegDemuxer.cpp
)

set(DRSDK_NET_SRC_FILES
    net/SockBase.cpp)

set(DRSDK_DECODER_SRC_FILES
    decoder/SwDecoder/DRMemoryVideoFrame.cpp
    decoder/SwDecoder/DRFFmpegVideoFrame.cpp)

set(DRSDK_MANAGER_SRC_FILE
)

set(DRSDK_INTERFACE_FILES
    interface/inc/drsdk.h
)

source_group("interface" FILES ${DRSDK_INTERFACE_SRC_FILES})
source_group("reader" FILES ${DRSDK_READER_SRC_FILES})
source_group("unit" FILES ${DRSDK_UNIT_SRC_FILES})
source_group("demux" FILES ${DRSDK_DEMUX_SRC_FILES})
source_group("net" FILES ${DRSDK_NET_SRC_FILES})
source_group("decoder" FILES ${DRSDK_DECODER_SRC_FILES})
source_group("manager" FILES ${DRSDK_MANAGER_SRC_FILE})
source_group("foundation" FILES ${DRSDK_FOUNDATION_SRC_FILES})

link_directories(${PROJECT_SOURCE_DIR}/../thirdparty/Windows/ffmpeg/lib)

if(${DRSDK_EXPORT})
    add_definitions(-DDRSDK_EXPORT)
endif()

message(STATUS "DRSDK_FLAD_SRC = " ${DRSDK_FLAD_SRC})

add_library(drsdk SHARED 
    ${DRSDK_INTERFACE_SRC_FILES}
    ${DRSDK_READER_SRC_FILES}
    ${DRSDK_UNIT_SRC_FILES}
    ${DRSDK_DEMUX_SRC_FILES}
    ${DRSDK_NET_SRC_FILES}
    ${DRSDK_DECODER_SRC_FILES}
    ${DRSDK_FOUNDATION_SRC_FILES}
    ${DRSDK_FLAD_SRC})

target_link_libraries(drsdk avcodec avdevice avformat avutil avfilter avutil postproc swresample swscale)
