cmake_minimum_required(VERSION 3.20)
project(LuminaX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_definitions(ASIO_STANDALONE _WIN32_WINNT=0x0601)

# Optimization flags for high performance
if(MSVC)
    add_compile_options(/O2;/Oi;/Ot;/GL;/arch:AVX2;/D_CRT_SECURE_NO_WARNINGS)
    add_link_options(/LTCG)
else()
    add_compile_options(-O3 -march=native -ffast-math -flto)
endif()

include(FetchContent)

# Fetch Asio (Header-only networking)
FetchContent_Declare(
    asio
    URL https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-30-2.zip
)
FetchContent_MakeAvailable(asio)

# Fetch Dear ImGui
FetchContent_Declare(
    imgui
    URL https://github.com/ocornut/imgui/archive/refs/tags/v1.90.4.zip
)
FetchContent_MakeAvailable(imgui)

# Fetch GLFW for the dashboard window
FetchContent_Declare(
    glfw
    URL https://github.com/glfw/glfw/archive/refs/tags/3.3.8.zip
)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
# Fetch httplib (REST API)
FetchContent_Declare(
    httplib
    URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.15.3.zip
)
FetchContent_MakeAvailable(httplib)

# Fetch nlohmann/json
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/archive/refs/tags/v3.11.2.zip
)
FetchContent_MakeAvailable(json)

if(WIN32)
    # Fetch GLFW for the dashboard window on Windows
    FetchContent_Declare(
        glfw
        URL https://github.com/glfw/glfw/archive/refs/tags/3.3.8.zip
    )
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)
endif()

# Find Industrial Libraries on Linux (Docker)
if(UNIX)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(RDKAFKA REQUIRED rdkafka++)
    find_library(ROCKSDB_LIB rocksdb REQUIRED)
    # prometheus-cpp might not have standard cmake config in ubuntu repos, usually link by name
endif()

# Include directories
include_directories(
    ${asio_SOURCE_DIR}/asio/include
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    ${httplib_SOURCE_DIR}
    ${json_SOURCE_DIR}/include
    include
    common
)
if(WIN32)
    include_directories(${glfw_SOURCE_DIR}/include)
endif()
if(UNIX)
    include_directories(${RDKAFKA_INCLUDE_DIRS})
endif()

# Core Matching Engine Library
add_library(lumina_core STATIC
    src/OrderBook.cpp
    src/MatchingEngine.cpp
    src/PersistenceManager.cpp
)
target_link_libraries(lumina_core PUBLIC nlohmann_json::nlohmann_json)

# Engine Service
add_executable(lumina_engine
    src/main.cpp
)
if(UNIX)
    target_link_libraries(lumina_engine PRIVATE lumina_core pthread ${ROCKSDB_LIB} rdkafka++ prometheus-cpp-core prometheus-cpp-pull)
else()
    target_link_libraries(lumina_engine PRIVATE lumina_core)
endif()

# Gateway Service
add_executable(lumina_gateway
    src/ApiGateway.cpp
)
if(UNIX)
    target_link_libraries(lumina_gateway PRIVATE lumina_core httplib::httplib rdkafka++ pthread)
else()
    target_link_libraries(lumina_gateway PRIVATE lumina_core httplib::httplib nlohmann_json::nlohmann_json)
endif()

# Dashboard (Only build on Windows)
if(WIN32)
    add_executable(lumina_dashboard
        dashboard/Dashboard.cpp
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )
    target_link_libraries(lumina_dashboard PRIVATE lumina_core glfw opengl32)
endif()
