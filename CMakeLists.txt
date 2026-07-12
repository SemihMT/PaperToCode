cmake_minimum_required(VERSION 3.20)
project(FPTC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  SDL3
  GIT_REPOSITORY  https://github.com/libsdl-org/SDL.git
  GIT_TAG         release-3.4.12
  GIT_SHALLOW     TRUE
)
FetchContent_MakeAvailable(SDL3)

add_executable(cgol src/main.cpp)
target_include_directories(cgol PRIVATE src)
target_link_libraries(cgol PRIVATE SDL3::SDL3)

add_custom_command(TARGET cgol POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:SDL3::SDL3>
    $<TARGET_FILE_DIR:cgol>)

set_target_properties(cgol PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
