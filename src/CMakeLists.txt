cmake_minimum_required(VERSION 3.28)
project(selaura_runtime LANGUAGES CXX)

set(SELAURA_RUNTIME_SOURCES
        main.cpp
        runtime.cpp
        hooks/hooks.cpp
)

if (WIN32)
    list(APPEND SELAURA_RUNTIME_SOURCES platform/windows.cpp)
endif ()

add_library(selaura_runtime SHARED ${SELAURA_RUNTIME_SOURCES})

target_compile_definitions(selaura_runtime PRIVATE SELAURA_RUNTIME_EXPORTS)

target_include_directories(selaura_runtime PRIVATE
        fmt
        EnTT
        spdlog
        libhat
        gsl
        glm
        glaze
        magic_enum
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(selaura_runtime PRIVATE
        EnTT::EnTT
        spdlog
        libhat
        Microsoft.GSL::GSL
        glm
        glaze::glaze
        magic_enum::magic_enum
)

if (NOT ANDROID)
    target_include_directories(selaura_runtime PRIVATE safetyhook)
    target_link_libraries(selaura_runtime PRIVATE safetyhook::safetyhook)
endif ()

if (WIN32)
    target_link_libraries(selaura_runtime PRIVATE
            runtimeobject.lib
            version.lib
    )
endif ()
