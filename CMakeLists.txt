
cmake_minimum_required(VERSION 3.24)

project(cuda_image_processing
    VERSION 1.0
    LANGUAGES CXX CUDA
)

# ----------------------------------------
# Language standards
# ----------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CUDA_STANDARD 20)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

# RTX 3060 = compute capability 8.6
set(CMAKE_CUDA_ARCHITECTURES 86)

# ----------------------------------------
# Find dependencies
# ----------------------------------------

find_package(SDL2 REQUIRED)

# ----------------------------------------
# Collect source files
# ----------------------------------------

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/*.cu"
)

file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.h"
    "${PROJECT_SOURCE_DIR}/src/*.hpp"
)

# ----------------------------------------
# Executable
# ----------------------------------------

add_executable(cuda_image_processing
    ${PROJECT_SOURCES}
    ${PROJECT_HEADERS}
)

# ----------------------------------------
# Include directories
# ----------------------------------------

target_include_directories(cuda_image_processing
    PRIVATE
        "${PROJECT_SOURCE_DIR}/src"
)

# ----------------------------------------
# Link libraries
# ----------------------------------------

target_link_libraries(cuda_image_processing
    PRIVATE
        SDL2::SDL2
)

# ----------------------------------------
# Compiler options
# ----------------------------------------

target_compile_options(cuda_image_processing PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>
)

# Enable separable compilation if CUDA files reference
# device functions defined in other CUDA translation units.
set_target_properties(cuda_image_processing PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
)

