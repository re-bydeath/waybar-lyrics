cmake_minimum_required(VERSION 4.4)
project(waybar_lyrics)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDBUS REQUIRED sdbus-c++)

add_executable(process_lyrics process_lyrics.cpp)


target_link_libraries(process_lyrics PUBLIC ${SDBUS_LIBRARIES})
target_include_directories(process_lyrics PUBLIC ${SDBUS_INCLUDE_DIR})