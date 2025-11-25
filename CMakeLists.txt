###############################################################################
cmake_minimum_required(VERSION 3.5...3.30)
project(lab)

enable_language(OBJC)

###############################################################################
find_package(OpenGL REQUIRED)

if(APPLE)
    add_definitions(-Wno-deprecated-declarations)
endif()

# C++11 flags
if(${CMAKE_CXX_COMPILER_ID} MATCHES GNU OR ${CMAKE_CXX_COMPILER_ID} MATCHES Clang)
  if(APPLE)
    if(XCODE)
      set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++11")
      set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libc++")
    else()
      set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -stdlib=libc++ -g")
    endif()
  else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -g")
  endif()
endif()

###############################################################################
# Library postfixes
set(CMAKE_RELEASE_POSTFIX "_r" CACHE STRING "Release postfix")
set(CMAKE_DEBUG_POSTFIX "_d" CACHE STRING "Debug postfix")
set(CMAKE_RELWITHDEBINFO_POSTFIX "_rd" CACHE STRING "Release with debug info postfix")
set(CMAKE_MINSIZEREL_POSTFIX "_mr" CACHE STRING "Minimum size release postfix")
mark_as_advanced(CMAKE_RELEASE_POSTFIX)
mark_as_advanced(CMAKE_DEBUG_POSTFIX)
mark_as_advanced(CMAKE_RELWITHDEBINFO_POSTFIX)
mark_as_advanced(CMAKE_MINSIZEREL_POSTFIX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(CMAKE_BINARY_DIR STREQUAL CMAKE_SOURCE_DIR)
  message(FATAL_ERROR "Please select another Build Directory! (like build/)")
endif()

###############################################################################
# External dependencies
add_subdirectory(external)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/external/rpavlik-cmake-modules-fe2273")
include(CreateLaunchers)
include(MSVCMultipleProcessCompile)

include_directories(
  external/glfw-3.4/include/GLFW/
  external/glm-0.9.7.1/
  external/glew-1.13.0/include/
  external/Simple-OpenGL-Image-Library/include/
  external/tinyxml2/include/
  external/tinyobjloader/include/
  .
)

set(ALL_LIBS
  ${OPENGL_LIBRARY}
  glfw
  GLEW_1130
  SOIL
  TINYXML2
)

add_definitions(
  -DTW_STATIC
  -DTW_NO_LIB_PRAGMA
  -DTW_NO_DIRECT3D
  -DGLEW_STATIC
  -D_CRT_SECURE_NO_WARNINGS
)

###############################################################################
# Lab05 executable
add_executable(lab05
  lab05/lab.cpp

  common/util.cpp
  common/util.h
  common/shader.cpp
  common/shader.h
  common/camera.cpp
  common/camera.h
  common/model.cpp
  common/model.h
  common/texture.cpp
  common/texture.h

  lab05/PhongShading.fragmentshader
  lab05/PhongShading.vertexshader
  lab05/GouraudShading.fragmentshader
  lab05/GouraudShading.vertexshader
  lab05/FlatShading.fragmentshader
  lab05/FlatShading.vertexshader
)

target_link_libraries(lab05
  ${ALL_LIBS}
)

###############################################################################
# Organize source groups
SOURCE_GROUP(common REGULAR_EXPRESSION ".*/common/.*")
SOURCE_GROUP(shaders REGULAR_EXPRESSION ".*/.*shader$")
SOURCE_GROUP(obj REGULAR_EXPRESSION ".*/.*obj$")

###############################################################################
# Post-build: copy executable and assets
if(NOT ${CMAKE_GENERATOR} MATCHES "Xcode")

  # Copy executable to build folder
  add_custom_command(TARGET lab05 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
      "$<TARGET_FILE:lab05>"
      "${CMAKE_BINARY_DIR}/"
  )

  # Copy assets (shaders, .obj, textures) to build folder
# Copy assets (shaders, .obj, textures) to build folder
  file(GLOB LAB05_ASSETS
      "${CMAKE_CURRENT_SOURCE_DIR}/lab05/*.vertexshader"
      "${CMAKE_CURRENT_SOURCE_DIR}/lab05/*.fragmentshader"
      "${CMAKE_CURRENT_SOURCE_DIR}/lab05/*.obj"
      "${CMAKE_CURRENT_SOURCE_DIR}/lab05/*.png"
      "${CMAKE_CURRENT_SOURCE_DIR}/lab05/*.jpg"
      "${CMAKE_CURRENT_SOURCE_DIR}/lab05/*.bmp"  # <--- ADD THIS LINE
  )

  foreach(ASSET ${LAB05_ASSETS})
    add_custom_command(TARGET lab05 POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy
        "${ASSET}"
        "${CMAKE_BINARY_DIR}/"
    )
  endforeach()
endif()

###############################################################################
# Xcode / Visual working directories
set_target_properties(lab05
  PROPERTIES
  XCODE_ATTRIBUTE_CONFIGURATION_BUILD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lab05/"
  PROJECT_LABEL "Lab 05 - Standard Shading"
  FOLDER "Exercise"
)
create_target_launcher(lab05 WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/lab05/")
create_default_target_launcher(lab05 WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/lab05/")
