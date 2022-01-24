cmake_minimum_required(VERSION 3.5)

project(drsdk)

include_directories(interface)
include_directories(decoder)
include_directories(decoder/SwDecoder)
include_directories(reader)
include_directories(render)
include_directories(unit)
include_directories(helper)
include_directories(manager)

#thirdparty library
include_directories(${PROJECT_SOURCE_DIR}/../thirdparty/${CMAKE_SYSTEM_NAME}/ffmpeg/include)

set(DRSDK_INTERFACE_SRC_FILES
    interface/drsdk.cpp
)

set(DRSDK_READER_SRC_FILES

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
    decoder/SwDecoder/DRVideoMemoryFrame.cpp)

source_group("interface" FILES ${DRSDK_INTERFACE_SRC_FILES})
source_group("reader" FILES ${DRSDK_READER_SRC_FILES})
source_group("unit" FILES ${DRSDK_UNIT_SRC_FILES})
source_group("demux" FILES ${DRSDK_DEMUX_SRC_FILES})
source_group("net" FILES ${DRSDK_NET_SRC_FILES})
source_group("decoder" FILES ${DRSDK_DECODER_SRC_FILES})

link_directories(${PROJECT_SOURCE_DIR}/../thirdparty/Windows/ffmpeg/lib)

add_library(drsdk SHARED 
    ${DRSDK_INTERFACE_SRC_FILES}
    ${DRSDK_READER_SRC_FILES}
    ${DRSDK_UNIT_SRC_FILES}
    ${DRSDK_DEMUX_SRC_FILES}
    ${DRSDK_NET_SRC_FILES}
    ${DRSDK_DECODER_SRC_FILES})

target_link_libraries(drsdk avcodec avdevice avformat avutil avfilter avutil postproc swresample swscale)
