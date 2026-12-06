cmake_minimum_required(VERSION 3.20)
project(lab3 C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

include(FetchContent)

set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
        GIT_SHALLOW    TRUE)

FetchContent_Declare(glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.1
        GIT_SHALLOW    TRUE)

FetchContent_Declare(stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG        master
        GIT_SHALLOW    TRUE)

FetchContent_Declare(tinyobjloader
        GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
        GIT_TAG        v2.0.0rc13
        GIT_SHALLOW    TRUE)

FetchContent_MakeAvailable(glfw glm stb tinyobjloader)

add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${stb_SOURCE_DIR})

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

add_executable(lab3
        src/main.cpp
        src/scene/Body.cpp
        src/render/Camera.cpp
        src/render/Cubemap.cpp
        src/render/Light.cpp
        src/render/Mesh.cpp
        src/render/Shader.cpp
        src/render/Texture.cpp)

target_include_directories(lab3 PRIVATE src)

target_link_libraries(lab3 PRIVATE glfw glad glm::glm stb tinyobjloader)

target_compile_definitions(lab3 PRIVATE ASSET_DIR="${CMAKE_SOURCE_DIR}/")

if (MINGW)
    target_link_options(lab3 PRIVATE -static-libgcc -static-libstdc++)
    get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
    if (EXISTS "${MINGW_BIN}/libwinpthread-1.dll")
        add_custom_command(TARGET lab3 POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${MINGW_BIN}/libwinpthread-1.dll" "$<TARGET_FILE_DIR:lab3>")
    endif ()
endif ()
