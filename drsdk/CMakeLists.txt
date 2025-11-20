cmake_minimum_required(VERSION 3.8)

project(drsdk)

macro(get_git_hash _git_hash)
    find_package(Git QUIET)
    if(GIT_FOUND)
      execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
        OUTPUT_VARIABLE ${_git_hash}
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
      )
    endif()
endmacro()

#compile parameters
#-Wall
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
set(GCC_COMPLIER_LESS_VERSION 7.3.1)
	if (CMAKE_CXX_COMPILER_VERSION VERSION_LESS ${GCC_COMPLIER_LESS_VERSION})
		message(FATAL_ERROR "need compiler version required ${GCC_COMPLIER_LESS_VERSION} or later, cur:" ${CMAKE_CXX_COMPILER_VERSION})
	endif() 
else()
	#vs2017
	set(MSVC_COMPLIER_LESS_VERSION 1911)
	if (MSVC_VERSION VERSION_LESS ${MSVC_COMPLIER_LESS_VERSION})
		message(FATAL_ERROR "need compiler version required ${MSVC_COMPLIER_LESS_VERSION} or later, cur:" ${MSVC_VERSION})
	endif() 
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP /DNOMINMAX  ")
    if(${CMAKE_BUILD_TYPE} STREQUAL "Release")
        set(CMAKE_CXX_FLAGS
            "${CMAKE_CXX_FLAGS} /O2 /Zi /EHs /GL")
    endif()
    set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "${CMAKE_SHARED_LINKER_FLAGS_RELEASE} /DEBUG /OPT:REF /OPT:ICF /LTCG:INCREMENTAL /GL")
endif()
set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_C_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN TRUE)
set(THIRDPARTY_ROOT_DIR ${PROJECT_SOURCE_DIR}/../thirdparty)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

set(VERSION_MAJOR 1)
set(VERSION_MINOR 0)
get_git_hash(GIT_HASH)

if(MSVC)
    set(VERSIONINFO_RC "${PROJECT_SOURCE_DIR}/VersionInfo.rc")
    configure_file(
        "${PROJECT_SOURCE_DIR}/VersionInfo.rc.in"
        "${VERSIONINFO_RC}"
    )
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(DRSDK_EXPORT "drsdk export" ON)
option(ENABLE_TRACY "enable tracy profiler" ON)

if(${ENABLE_TRACY})
    add_definitions(-DTRACY_ENABLE)
endif()

include_directories(interface)
include_directories(interface/inc)
include_directories(unit)
include_directories(helper)
include_directories(manager)
include_directories(foundation)
include_directories(foundation/decoder)
include_directories(foundation/demuxer)
include_directories(foundation/thread)
include_directories(foundation/videoRender)
include_directories(foundation/videoRender/OpenGLRender)
include_directories(foundation/audioRender)
include_directories(foundation/frame)
include_directories(foundation/sample)
include_directories(foundation/packet)
include_directories(foundation/log)
include_directories(foundation/reader)
include_directories(foundation/allocator)
include_directories(foundation/net)
include_directories(foundation/net/socket)
include_directories(foundation/net/socket/iocp)

set(CMAKE_INSTALL_PREFIX ${PROJECT_SOURCE_DIR}/../install CACHE PATH ${PROJECT_SOURCE_DIR}/cache FORCE)

#thirdparty library
include_directories(${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/include)
include_directories(${THIRDPARTY_ROOT_DIR}/glad/include)
include_directories(${THIRDPARTY_ROOT_DIR}/libz/${CMAKE_SYSTEM_NAME}/include)
include_directories(${THIRDPARTY_ROOT_DIR}/libpng/${CMAKE_SYSTEM_NAME}/include)
include_directories(${THIRDPARTY_ROOT_DIR}/fftw/${CMAKE_SYSTEM_NAME}/include)
if(${ENABLE_TRACY})
    include_directories(${THIRDPARTY_ROOT_DIR}/tracy/${CMAKE_SYSTEM_NAME}/include)
endif()

set(LIBZ_LIBRARY_NAME zlib)
set(LIBPNG_LIBRARY_NAME libpng16)

if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
    set(INSTALL_SUFFIX dll)
    if(${CMAKE_BUILD_TYPE} STREQUAL "Debug")
        set(LIBZ_LIBRARY_NAME zlibd)
        set(LIBPNG_LIBRARY_NAME libpng16d)
    endif()
elseif(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set(LIBZ_LIBRARY_NAME z)
    set(LIBPNG_LIBRARY_NAME png16)
    set(INSTALL_SUFFIX so)
endif()

set(DRSDK_GLAD_SRC 
    ${THIRDPARTY_ROOT_DIR}/glad/src/glad.c
)

set(DRSDK_INTERFACE_SRC_FILES
    interface/DRSDKImpl.cpp
    interface/DRPlayerImpl.cpp
)

set(DRSDK_VIDEO_RENDER_SRC_FILES
    foundation/videoRender/OpenGLRender/DROpenGLTextureUpLinkRender.cpp
    foundation/videoRender/OpenGLRender/DROpenGLShader.cpp
    foundation/videoRender/OpenGLRender/DROpenGLShaderFactory.cpp
    foundation/videoRender/OpenGLRender/DROpenGLShaderRender.cpp
    foundation/videoRender/OpenGLRender/DRYuv420ToRgbaShader.cpp
    foundation/videoRender/OpenGLRender/DROpenGLRGBARender.cpp
    foundation/videoRender/OpenGLRender/DROpenGLRGBAShader.cpp
)

set(DRSDK_AUDIO_RENDER_SRC_FILES
    foundation/audioRender/DROpenALAudioRender.cpp
)
if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
    set(DRSDK_AUDIO_RENDER_SRC_FILES
        ${DRSDK_AUDIO_RENDER_SRC_FILES}
        foundation/audioRender/DRWindowsAudioRender.cpp)

    set(DRSDK_GLAD_SRC
        ${DRSDK_GLAD_SRC}
        ${THIRDPARTY_ROOT_DIR}/glad/src/glad_wgl.c
    )
endif()

set(DRSDK_SHADER_SRC_FILES
    foundation/videoRender/OpenGLRender/DRYuv420ToRgbaShader.cpp
)

# set(DRSDK_UNIT_SRC_FILES
#     unit/DRBaseUnit.cpp
#     unit/DRRenderUnit.cpp
#     unit/DRVideoReaderUnit.cpp
#     unit/DRVideoThreadConvertUnit.cpp
#     unit/DRAudioRenderUnit.cpp
#     unit/DRAudioReaderUnit.cpp
# )

aux_source_directory(unit DRSDK_UNIT_SRC_FILES)

set(DRSDK_DEMUXER_SRC_FILES
    foundation/demuxer/DRFFmpegDemuxer.cpp
)

set(DRSDK_NET_SRC_FILES
    foundation/net/socket/SockBase.cpp
	foundation/net/socket/TcpSock.cpp
    foundation/net/socket/iocp/AutoBuffer.cpp
    foundation/net/socket/iocp/PerIoContext.cpp
    foundation/net/socket/iocp/SelectorIOCP.cpp
)

set(DRSDK_DECODER_SRC_FILES
    foundation/decoder/DRFFMpegSwVideoDecoder.cpp
    foundation/decoder/DRFFMpegHwVideoDecoder.cpp
    foundation/decoder/DRFFMpegAudioDecoder.cpp
)

set(DRSDK_THREAD_SRC_FILES
    foundation/thread/DRThreadPool.cpp
)

set(DRSDK_MANAGER_SRC_FILE
    manager/DRGraph.cpp
    manager/DRGraphContext.cpp
    manager/DROpenGLContext.cpp
    manager/DRPipelinePool.cpp
)

set(DRSDK_INTERFACE_FILES
    interface/inc/DRBasicDef.h
    interface/inc/DRListener.h
    interface/inc/DRPlayer.h
    interface/inc/DRSDK.h
)

set(DRSDK_FRAME_SRC_FILES
    foundation/frame/DRFFmpegVideoFrame.cpp
    foundation/frame/DRMemoryVideoFrame.cpp
    foundation/frame/DROpenGLVideoFrame.cpp
)

set(DRSDK_SAMPLES_SRC_FILES
    foundation/sample/DRFFMpegAudioSample.cpp
)

set(DRSDK_LOG_SRC_FILES
    foundation/log/DRLog.cpp
)

set(DRSDK_READER_SRC_FILES
    foundation/reader/DRStreamReader.cpp
    foundation/reader/DRAudioStreamReader.cpp
)

set(DRSDK_ALLOCATOR_SRC_FILES
    foundation/allocator/DROpenGLVideoFrameAllocator.cpp
    foundation/allocator/DRAudioSampleAllocator.cpp
)

set(DRSDK_HELPER_SRC_FILES
    helper/DRMediaHelper.cpp
    helper/DROpenGLHelper.cpp
    helper/DRPngHelper.cpp
    helper/DRAudioHelper.cpp
    helper/DRUtils.cpp
    helper/DRBufferQueue.cpp
)

set(DRSDK_FOUNDATION_SRC_FILES
    ${DRSDK_VIDEO_RENDER_SRC_FILES}
    ${DRSDK_AUDIO_RENDER_SRC_FILES}
    ${DRSDK_DECODER_SRC_FILES}
    ${DRSDK_DEMUXER_SRC_FILES}
    ${DRSDK_FRAME_SRC_FILES}
    ${DRSDK_LOG_SRC_FILES}
    ${DRSDK_READER_SRC_FILES}
    ${DRSDK_ALLOCATOR_SRC_FILES}
    ${DRSDK_SHADER_SRC_FILES}
    ${DRSDK_HELPER_SRC_FILES}
    ${DRSDK_SAMPLES_SRC_FILES}
    ${DRSDK_THREAD_SRC_FILES}
)

source_group("interface" FILES ${DRSDK_INTERFACE_SRC_FILES})
source_group("unit" FILES ${DRSDK_UNIT_SRC_FILES})
source_group("demux" FILES ${DRSDK_DEMUX_SRC_FILES})
source_group("net" FILES ${DRSDK_NET_SRC_FILES})
source_group("manager" FILES ${DRSDK_MANAGER_SRC_FILE})
source_group("foundation" FILES ${DRSDK_FOUNDATION_SRC_FILES})
source_group("helper" FILES ${DRSDK_HELPER_SRC_FILES})

if(${DRSDK_EXPORT})
    add_definitions(-DDRSDK_EXPORT)
endif()

add_library(drsdk SHARED 
    ${DRSDK_INTERFACE_SRC_FILES}
    ${DRSDK_READER_SRC_FILES}
    ${DRSDK_UNIT_SRC_FILES}
    ${DRSDK_DEMUX_SRC_FILES}
    ${DRSDK_NET_SRC_FILES}
    ${DRSDK_DECODER_SRC_FILES}
    ${DRSDK_FOUNDATION_SRC_FILES}
    ${DRSDK_GLAD_SRC}
    ${DRSDK_MANAGER_SRC_FILE}
    ${DRSDK_HELPER_SRC_FILES}
    ${VERSIONINFO_RC})

target_link_directories(drsdk PRIVATE ${THIRDPARTY_ROOT_DIR}/libz/${CMAKE_SYSTEM_NAME}/lib)
target_link_directories(drsdk PRIVATE ${THIRDPARTY_ROOT_DIR}/libpng/${CMAKE_SYSTEM_NAME}/lib)
target_link_directories(drsdk PRIVATE ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/lib)
target_link_directories(drsdk PRIVATE ${THIRDPARTY_ROOT_DIR}/fftw/${CMAKE_SYSTEM_NAME}/lib)
if(${ENABLE_TRACY})
    target_link_directories(drsdk PRIVATE ${THIRDPARTY_ROOT_DIR}/tracy/${CMAKE_SYSTEM_NAME}/lib/${CMAKE_BUILD_TYPE})
endif()


target_link_libraries(drsdk PRIVATE avcodec avdevice avformat avutil avfilter avutil swresample swscale)
target_link_libraries(drsdk PRIVATE ${LIBZ_LIBRARY_NAME})
target_link_libraries(drsdk PRIVATE ${LIBPNG_LIBRARY_NAME})
target_link_libraries(drsdk PRIVATE TracyClient)
target_link_libraries(drsdk PRIVATE libfftw3-3)

if(WIN32)
add_definitions(-D_WINSOCK_DEPRECATED_NO_WARNINGS)
target_link_libraries(drsdk PRIVATE Ws2_32.lib mmdevapi.lib winmm.lib uuid.lib d3d11.lib)
endif()

add_custom_command(
    TARGET drsdk
    POST_BUILD
    # 复制第三方库动态库
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/libz/${CMAKE_SYSTEM_NAME}/bin/${LIBZ_LIBRARY_NAME}.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/libpng/${CMAKE_SYSTEM_NAME}/bin/${LIBPNG_LIBRARY_NAME}.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avcodec-62.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avfilter-11.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avdevice-62.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avformat-62.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avutil-60.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/swresample-6.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/swscale-9.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/fftw/${CMAKE_SYSTEM_NAME}/lib/libfftw3-3.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    # # 复制Qt相关动态库
    # COMMAND ${CMAKE_COMMAND} -E copy $ENV{QTDIR}/bin/Qt5Core.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    # COMMAND ${CMAKE_COMMAND} -E copy $ENV{QTDIR}/bin/Qt5Gui.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    # COMMAND ${CMAKE_COMMAND} -E copy $ENV{QTDIR}/bin/Qt5Widgets.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    # COMMAND ${CMAKE_COMMAND} -E copy $ENV{QTDIR}/bin/Qt5OpenGL.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
    # COMMAND ${CMAKE_COMMAND} -E copy $ENV{QTDIR}/bin/Qt5Network.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
)

# 复制Tracy库的动态库
# if(${ENABLE_TRACY})
#     add_custom_command(
#         TARGET drsdk
#         POST_BUILD
#         COMMAND ${CMAKE_COMMAND} -E copy ${THIRDPARTY_ROOT_DIR}/tracy/${CMAKE_SYSTEM_NAME}/bin/TracyClient.${INSTALL_SUFFIX} ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
#     )
# endif()

# 确保drsdk自身的动态库也被复制到正确位置
add_custom_command(
    TARGET drsdk
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:drsdk> ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}
)

set(INSTALL_DEPENDENT_FILES
    ${THIRDPARTY_ROOT_DIR}/libz/${CMAKE_SYSTEM_NAME}/bin/${LIBZ_LIBRARY_NAME}.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/libpng/${CMAKE_SYSTEM_NAME}/bin/${LIBPNG_LIBRARY_NAME}.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avcodec-58.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avfilter-7.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avdevice-58.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avformat-58.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/avutil-56.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/postproc-55.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/swresample-3.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/ffmpeg/${CMAKE_SYSTEM_NAME}/bin/swscale-5.${INSTALL_SUFFIX}
    ${THIRDPARTY_ROOT_DIR}/fftw/${CMAKE_SYSTEM_NAME}/lib/libfftw3-3.${INSTALL_SUFFIX}
)

# 如果启用了Tracy，添加Tracy库到安装依赖文件列表
if(${ENABLE_TRACY})
    list(APPEND INSTALL_DEPENDENT_FILES ${THIRDPARTY_ROOT_DIR}/tracy/${CMAKE_SYSTEM_NAME}/bin/TracyClient.${INSTALL_SUFFIX})
endif()

# 添加Qt相关动态库到安装依赖文件列表
# 确保QTDIR环境变量已设置
if(NOT DEFINED ENV{QTDIR})
    message(WARNING "QTDIR environment variable is not set. Qt libraries will not be included in installation.")
else()
    set(QT_BIN_DIR $ENV{QTDIR}/bin)
    list(APPEND INSTALL_DEPENDENT_FILES 
        ${QT_BIN_DIR}/Qt5Core.${INSTALL_SUFFIX}
        ${QT_BIN_DIR}/Qt5Gui.${INSTALL_SUFFIX}
        ${QT_BIN_DIR}/Qt5Widgets.${INSTALL_SUFFIX}
        ${QT_BIN_DIR}/Qt5OpenGL.${INSTALL_SUFFIX}
        ${QT_BIN_DIR}/Qt5Network.${INSTALL_SUFFIX}
    )
endif()

# install(TARGETS ${PROJECT_NAME}
#         DESTINATION lib/${CMAKE_BUILD_TYPE})
# install(FILES ${INSTALL_DEPENDENT_FILES}
#         DESTINATION bin/${CMAKE_BUILD_TYPE})
# install(FILES ${DRSDK_INTERFACE_FILES} DESTINATION include)

install(FILES ${DRSDK_INTERFACE_FILES} DESTINATION include)

install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION bin/${CMAKE_BUILD_TYPE})

install(TARGETS ${PROJECT_NAME}
        ARCHIVE DESTINATION lib/${CMAKE_BUILD_TYPE})

install(FILES ${INSTALL_DEPENDENT_FILES}
        DESTINATION bin/${CMAKE_BUILD_TYPE})
