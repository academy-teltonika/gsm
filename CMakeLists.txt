cmake_minimum_required(VERSION 3.10)
project(gsm C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(EXECUTABLE gsm)

file(GLOB SOURCES "src/*.c")
file(GLOB_RECURSE HEADERS "deps/libserialport/libserialport.h")

# set(INCLUDE_DIRS "")
# foreach(header ${HEADERS})
    # (dir ${header} DIRECTORY)
    # list(APPEND INCLUDE_DIRS ${dir})
# endforeach()
# list(REMOVE_DUPLICATES INCLUDE_DIRS)

# include_directories(
  # ${INCLUDE_DIRS}
  # /usr/local/include/libtuya
# )

add_executable(${EXECUTABLE} ${SOURCES})

link_directories(./deps/libserialport/.libs)
target_link_libraries(${EXECUTABLE} PRIVATE
    libserialport.a
)

target_compile_options(${EXECUTABLE} PRIVATE
    $<$<CONFIG:DEBUG>: -Wall -fsanitize=address -g >
)

target_link_options(${EXECUTABLE} PRIVATE
    $<$<CONFIG:DEBUG>: -fsanitize=address >
)
