cmake_minimum_required(VERSION 3.20)
project(lab3 C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # для IntelliSense у VS Code
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)   # сумісність старих CMakeLists бібліотек з CMake 4.x

# ---------------------------------------------------------------------------
# Сторонні бібліотеки: CMake сам завантажує їх з GitHub під час першого configure
# ---------------------------------------------------------------------------
include(FetchContent)

# GLFW: вікно, клавіатура, миша
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
        GIT_SHALLOW    TRUE)

# GLM: вектори й матриці трансформації
FetchContent_Declare(glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.1
        GIT_SHALLOW    TRUE)

# stb: stb_image для завантаження текстур
FetchContent_Declare(stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG        master
        GIT_SHALLOW    TRUE)

# tinyobjloader: завантаження моделей .obj
FetchContent_Declare(tinyobjloader
        GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
        GIT_TAG        v2.0.0rc13
        GIT_SHALLOW    TRUE)

FetchContent_MakeAvailable(glfw glm stb tinyobjloader)

# stb не має CMakeLists: робимо з нього header-only ціль
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${stb_SOURCE_DIR})

# GLAD: завантажувач функцій OpenGL 3.3 Core (згенерований, лежить у external/glad)
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# ---------------------------------------------------------------------------
# Наша програма
# ---------------------------------------------------------------------------
add_executable(lab3
        src/main.cpp
        src/Shader.cpp
        src/Camera.cpp
        src/Texture.cpp
        src/Mesh.cpp)

target_link_libraries(lab3 PRIVATE glfw glad glm::glm stb tinyobjloader)

# Шлях до shaders/ і assets/: програма знаходить їх незалежно від того, звідки її запущено
target_compile_definitions(lab3 PRIVATE ASSET_DIR="${CMAKE_SOURCE_DIR}/")

# MinGW: libgcc/libstdc++ вшиваємо в .exe, а libwinpthread-1.dll копіюємо поруч,
# щоб програма запускалась без папки компілятора в PATH
if (MINGW)
    target_link_options(lab3 PRIVATE -static-libgcc -static-libstdc++)
    get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
    if (EXISTS "${MINGW_BIN}/libwinpthread-1.dll")
        add_custom_command(TARGET lab3 POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${MINGW_BIN}/libwinpthread-1.dll" "$<TARGET_FILE_DIR:lab3>")
    endif ()
endif ()
