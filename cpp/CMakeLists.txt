cmake_minimum_required(VERSION 3.18)
project(godotextension)

set(CMAKE_CXX_STANDARD 17)
add_subdirectory(${CMAKE_SOURCE_DIR}/godot-cpp)

file(GLOB_RECURSE SRC_FILES ${CMAKE_SOURCE_DIR}/src/*.cpp)


get_target_property(NAME_SUFFIX godot-cpp GODOTCPP_SUFFIX)

add_library(godotextension SHARED ${SRC_FILES})
target_link_libraries(godotextension godot-cpp)
set_target_properties(godotextension PROPERTIES
    OUTPUT_NAME godotextension${NAME_SUFFIX}
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../lib/
)