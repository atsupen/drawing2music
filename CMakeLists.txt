cmake_minimum_required(VERSION 3.20)
project(drawing2music)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH /opt/homebrew/opt/raylib)

find_package(PkgConfig REQUIRED)

pkg_check_modules(
    RAYLIB
    REQUIRED
    IMPORTED_TARGET
    raylib
)

add_library(miniaudio STATIC engine/src/audio_backend/miniaudio_imp.cpp)
target_include_directories(miniaudio PUBLIC third_party/miniaudio/)
set_target_properties(miniaudio PROPERTIES LINKER_LANGUAGE CXX)

add_library(SPSCQueue STATIC engine/src/synth/SPSCQueue_imp.cpp)
target_include_directories(SPSCQueue PUBLIC third_party/SPSCQueue/)
set_target_properties(SPSCQueue PROPERTIES LINKER_LANGUAGE CXX)

add_library(adsr STATIC engine/src/synth/adsr_envelope.cpp)
target_include_directories(adsr PUBLIC engine/src/synth include)

add_library(synth STATIC engine/src/synth/voice.cpp)
target_include_directories(synth PUBLIC engine/src/synth include)
target_link_libraries(synth PUBLIC SPSCQueue adsr)

add_library(audio_proc STATIC engine/src/audio_backend/audio.cpp)
target_include_directories(audio_proc PUBLIC engine/src/audio_backend include)
target_link_libraries(audio_proc PUBLIC miniaudio synth)

add_library(image_proc STATIC engine/src/ui/image_proc.cpp)
target_include_directories(image_proc PUBLIC engine/src/ui include)
target_link_libraries(image_proc PUBLIC PkgConfig::RAYLIB)

add_library(interface STATIC engine/src/ui/interface.cpp)
target_include_directories(interface PUBLIC engine/src/ui include)
target_link_libraries(interface PUBLIC PkgConfig::RAYLIB)

add_executable(
    main
    engine/main.cpp
)

target_compile_features(
    main
    PRIVATE
    cxx_std_20
)

target_link_libraries(
    main
    PRIVATE
    interface
    audio_proc
)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()
# add_compile_options(-Wall -Wextra -Wunused-variable)