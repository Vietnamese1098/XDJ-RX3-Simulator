cmake_minimum_required(VERSION 3.22)
project(XDJRX3AudioEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(oboe)

add_library(xdj_audio SHARED
    audio/AudioEngine.cpp
    audio/AudioEngineJni.cpp
)

target_include_directories(xdj_audio PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/audio
)

target_link_libraries(xdj_audio PRIVATE oboe android log)
