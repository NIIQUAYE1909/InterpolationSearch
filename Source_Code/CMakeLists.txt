cmake_minimum_required(VERSION 3.16)
project(InterpolationSearch LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()
if(MINGW)
  add_link_options(-static -static-libgcc -static-libstdc++)
endif()

# Core algorithm library (no GUI dependency)
add_library(isearch src/interpolation_search.cpp)
target_include_directories(isearch PUBLIC src)

add_executable(test_search tests/test_search.cpp)
target_link_libraries(test_search PRIVATE isearch)

add_executable(benchmark benchmark/benchmark.cpp)
target_link_libraries(benchmark PRIVATE isearch)

# GUI (raylib + raygui are downloaded automatically on first configure; needs internet once)
option(BUILD_GUI "Build the graphical visualiser" ON)
if(BUILD_GUI)
  include(FetchContent)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.5 GIT_SHALLOW TRUE)
  FetchContent_Declare(raygui GIT_REPOSITORY https://github.com/raysan5/raygui.git GIT_TAG 4.0 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(raylib raygui)

  set(GUI_SOURCES src/main.cpp)
  if(WIN32)
    list(APPEND GUI_SOURCES assets/app.rc)
  endif()
  add_executable(interpolation_gui ${GUI_SOURCES})
  target_include_directories(interpolation_gui PRIVATE ${raygui_SOURCE_DIR}/src)
  target_link_libraries(interpolation_gui PRIVATE isearch raylib)
  add_custom_command(TARGET interpolation_gui POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:interpolation_gui>/assets")
endif()
