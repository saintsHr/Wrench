cmake_minimum_required(VERSION 3.15)

project(Wrench VERSION 0.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(GLFW_INCLUDE_NONE ON)

find_program(CCACHE_PROGRAM ccache)

if(CCACHE_PROGRAM)
    set(CMAKE_C_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
endif()

include(CMakePackageConfigHelpers)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

file(GLOB SHADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.glsl
)

set(SHADER_SCRIPT
    ${CMAKE_CURRENT_SOURCE_DIR}/scripts/embed-shaders.sh
)

set(GENERATED_SHADER_DIR
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

set(GENERATED_SHADER_CPP
    ${GENERATED_SHADER_DIR}/_embedded_shaders.cpp
)

set(GENERATED_SHADER_HPP
    ${GENERATED_SHADER_DIR}/_embedded_shaders.hpp
)

add_custom_command(
    OUTPUT
        ${GENERATED_SHADER_CPP}
        ${GENERATED_SHADER_HPP}

    COMMAND
        ${CMAKE_COMMAND} -E make_directory ${GENERATED_SHADER_DIR}

    COMMAND
        bash ${SHADER_SCRIPT}
        ${GENERATED_SHADER_CPP}
        ${GENERATED_SHADER_HPP}

    DEPENDS
        ${SHADER_SCRIPT}
        ${SHADERS}

    VERBATIM
)

add_library(Wrench STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/core/engine.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/window/window.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/renderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/shader/shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/shader/shader_storage.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/mesh.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/passes/present.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/passes/scene.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/passes/fxaa.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/passes/hdr.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/renderer/target.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/scene/components/camera.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/scene/components/drawable.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/scene/components/transform.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/scene/scene.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/scene/component.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/scene/entity.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/utils/log.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/utils/timer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/utils/vector/vec3.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/utils/vector/vec2.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/assets/image.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/assets/texture.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/assets/manager.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/input/keyboard.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/wrench/input/mouse.cpp

    ${GENERATED_SHADER_CPP}

    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/src/glad.c
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/src/stb_image.c
)

add_library(Wrench::Wrench ALIAS Wrench)

set_source_files_properties(
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/src/glad.c
    PROPERTIES COMPILE_OPTIONS "-w"
)

target_include_directories(Wrench PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_include_directories(Wrench SYSTEM PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/include
)

target_include_directories(Wrench PRIVATE
    ${GENERATED_SHADER_DIR}
)

target_link_libraries(Wrench PUBLIC
    glfw
    OpenGL::GL
)

target_compile_options(Wrench PRIVATE
    $<$<CONFIG:Debug>:
        -g3
        -O0
        -Werror
        -fno-omit-frame-pointer
        -fno-inline
        -fstack-protector-all
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -Wimplicit-fallthrough
        -Wcast-align
        -Wcast-qual
        -Wstrict-aliasing
        $<$<COMPILE_LANGUAGE:CXX>:
            -Wnon-virtual-dtor
            -Wold-style-cast
            -Woverloaded-virtual
        >
    >
    $<$<CONFIG:Release>:
        -O3
        -DNDEBUG
        -g0
        -funroll-loops
        -ffunction-sections
        -fno-omit-frame-pointer
        -fvisibility=hidden
        -fdata-sections
    >
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(Wrench PRIVATE
        $<$<CONFIG:Debug>:
            $<$<COMPILE_LANGUAGE:CXX>:
                -Wuseless-cast
            >
        >
    )
endif()

add_custom_target(copy_compile_commands ALL
    COMMAND
        ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_BINARY_DIR}/compile_commands.json
        ${CMAKE_BINARY_DIR}/../compile_commands.json

    VERBATIM
)

install(TARGETS Wrench
    EXPORT WrenchTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/wrench
    DESTINATION include
)

install(EXPORT WrenchTargets
    FILE WrenchTargets.cmake
    NAMESPACE Wrench::
    DESTINATION lib/cmake/Wrench
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/WrenchConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/WrenchConfig.cmake
    INSTALL_DESTINATION lib/cmake/Wrench
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/WrenchConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMinorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/WrenchConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/WrenchConfigVersion.cmake
    DESTINATION lib/cmake/Wrench
)
