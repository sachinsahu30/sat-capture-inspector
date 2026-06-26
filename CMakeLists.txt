cmake_minimum_required(VERSION 3.16)
project(signal_archive_tools LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB SAT_CORE CONFIGURE_DEPENDS src/*.cpp src/pipeline/*.cpp)
add_library(signal_archive STATIC ${SAT_CORE})
target_include_directories(signal_archive PUBLIC include)
target_compile_options(signal_archive PRIVATE $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>)

add_executable(sat-inspect tools/sat_inspect.cpp)
target_link_libraries(sat-inspect PRIVATE signal_archive)
