cmake_minimum_required(VERSION 3.20)
project(ProjectName LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g3 -Wall")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O2 -g -DNDEBUG")
# set(CMAKE_CXX_LINKER_FLAGS_RELEASE "-s")

# Executable location - uncomment to place exe created to /app folder
set(APP_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/app")
file(MAKE_DIRECTORY "${APP_OUTPUT_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${APP_OUTPUT_DIR}")

set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)

# Internal code - include all sources recursively. You still need to delete the build folder, if new source files are added
file(GLOB_RECURSE PROJECT_SOURCES
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/*.c"
)

# External code - uncomment to add an include folder
# set(PROJECT_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")
# file(MAKE_DIRECTORY "${PROJECT_INCLUDE_DIR}")
# include_directories("${PROJECT_INCLUDE_DIR}")

# External libraries - uncomment to load dependencies
# set(PROJECT_LIB_DIR "${CMAKE_SOURCE_DIR}/lib")
# file(MAKE_DIRECTORY "${PROJECT_LIB_DIR}")
# link_directories("${PROJECT_LIB_DIR}")
# Example: link with "example.lib" or "libexample.a" if they exist
# target_link_libraries(ProjectName PRIVATE example)

# Reduce the release executable size by symbol stripping (-s)
#target_link_options(ProjectName PRIVATE
#    $<$<CONFIG:Release>:-s>
#)

add_executable(ProjectName ${PROJECT_SOURCES})