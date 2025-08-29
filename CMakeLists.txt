cmake_minimum_required(VERSION 3.10)
project(gsm C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)

set(EXECUTABLE gsm)

file(GLOB SOURCES
    "${PROJECT_SOURCE_DIR}/src/*.c"
    "${PROJECT_SOURCE_DIR}/src/commands/*.c"
    "${PROJECT_SOURCE_DIR}/src/utils/*.c"
)
set(HEADERS "deps/libserialport/libserialport.h")

add_executable(${EXECUTABLE} ${SOURCES} ${HEADERS})
target_include_directories(${EXECUTABLE} PRIVATE "deps/libserialport")
target_include_directories(${EXECUTABLE} PRIVATE "src")
target_compile_definitions(${EXECUTABLE} PRIVATE PARSER_DEBUG)

set(CMAKE_FIND_ROOT_PATH "${CMAKE_SOURCE_DIR}")
find_library(LIBSERIALPORT NAMES libserialport.so PATHS "${CMAKE_SOURCE_DIR}/deps/libserialport/.libs" REQUIRED)
target_link_libraries(${EXECUTABLE} PRIVATE
    ${LIBSERIALPORT}
)

target_compile_options(${EXECUTABLE} PRIVATE
    $<$<CONFIG:DEBUG>: -Wall -fsanitize=address -g >
)

target_link_options(${EXECUTABLE} PRIVATE
    $<$<CONFIG:DEBUG>: -fsanitize=address -static-libasan -g >
)
