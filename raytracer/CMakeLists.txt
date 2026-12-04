cmake_minimum_required(VERSION 3.20)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# --- Dépendances (téléchargées à la configuration) ---------------------------
include(FetchContent)

# stb : écriture d'images en un seul fichier d'en-tête (sortie PNG)
FetchContent_Declare(stb
  GIT_REPOSITORY https://github.com/nothings/stb.git
  GIT_TAG        6b5799bae8a1fe3792691ef4b72ae26434c3e799)
FetchContent_MakeAvailable(stb)   # stb n'a pas de CMakeLists : on le télécharge seulement
add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE ${stb_SOURCE_DIR})

# doctest : bibliothèque légère de tests unitaires
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG        v2.4.12
  # doctest tient en un en-tête : on le télécharge sans exécuter son CMakeLists.txt
  # (son cmake_minimum_required(VERSION 3.5) déclenche un avertissement d'obsolescence).
  SOURCE_SUBDIR  do-not-configure)
FetchContent_MakeAvailable(doctest)
add_library(doctest INTERFACE)
add_library(doctest::doctest ALIAS doctest)
target_include_directories(doctest SYSTEM INTERFACE ${doctest_SOURCE_DIR})

# --- Avertissements -----------------------------------------------------------
add_library(project_warnings INTERFACE)
if(MSVC)
  target_compile_options(project_warnings INTERFACE /W4 /permissive-)
else()
  target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# --- Bibliothèque principale (tout sauf main), partagée par le programme et les tests
add_library(rt_core STATIC src/image.cpp)
target_include_directories(rt_core PUBLIC src)
target_link_libraries(rt_core PUBLIC stb PRIVATE project_warnings)
if(MSVC)
  target_compile_definitions(rt_core PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# --- Exécutable -------------------------------------------------------------
add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE rt_core project_warnings)

# --- Tests --------------------------------------------------------------------
enable_testing()
add_executable(rt_tests tests/test_main.cpp tests/test_vec3.cpp tests/test_ray.cpp tests/test_sphere.cpp)
target_link_libraries(rt_tests PRIVATE rt_core doctest::doctest project_warnings)
add_test(NAME rt_tests COMMAND rt_tests)
