cmake_minimum_required(VERSION 3.20)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# --- Dependencies (downloaded at configure time) -----------------------------
include(FetchContent)

# stb: single-header image writer (PNG output)
FetchContent_Declare(stb
  GIT_REPOSITORY https://github.com/nothings/stb.git
  GIT_TAG        6b5799bae8a1fe3792691ef4b72ae26434c3e799)
FetchContent_MakeAvailable(stb)   # stb has no CMakeLists: this only downloads it
add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE ${stb_SOURCE_DIR})

# doctest: lightweight unit-test framework
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG        v2.4.12)
FetchContent_MakeAvailable(doctest)

# --- Warnings -----------------------------------------------------------------
add_library(project_warnings INTERFACE)
if(MSVC)
  target_compile_options(project_warnings INTERFACE /W4 /permissive-)
else()
  target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# --- Core library (everything except main), shared by the app and the tests ---
add_library(rt_core STATIC src/image.cpp)
target_include_directories(rt_core PUBLIC src)
target_link_libraries(rt_core PUBLIC stb PRIVATE project_warnings)
if(MSVC)
  target_compile_definitions(rt_core PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# --- Executable ---------------------------------------------------------------
add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE rt_core project_warnings)

# --- Tests --------------------------------------------------------------------
enable_testing()
add_executable(rt_tests tests/test_main.cpp tests/test_vec3.cpp tests/test_ray.cpp tests/test_sphere.cpp)
target_link_libraries(rt_tests PRIVATE rt_core doctest::doctest project_warnings)
add_test(NAME rt_tests COMMAND rt_tests)
