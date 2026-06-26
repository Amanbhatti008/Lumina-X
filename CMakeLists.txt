cmake_minimum_required(VERSION 3.20)
project(LuminaX LANGUAGES CXX)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_definitions(ASIO_STANDALONE _WIN32_WINNT=0x0601)

if(MSVC)
    add_compile_options(/O2;/Oi;/Ot;/GL;/arch:AVX2;/D_CRT_SECURE_NO_WARNINGS)
    add_link_options(/LTCG)
else()
    add_compile_options(-O3 -march=native -ffast-math -flto)
endif()

include(FetchContent)

# Standard dependencies
FetchContent_Declare(asio URL https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-30-2.zip)
FetchContent_Declare(imgui URL https://github.com/ocornut/imgui/archive/refs/tags/v1.90.4.zip)
FetchContent_Declare(httplib URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.15.3.zip)
FetchContent_Declare(json URL https://github.com/nlohmann/json/archive/refs/tags/v3.11.2.zip)
FetchContent_Declare(prometheus-cpp URL https://github.com/jupp0r/prometheus-cpp/archive/refs/tags/v1.2.4.zip)

FetchContent_MakeAvailable(asio imgui httplib json prometheus-cpp)

if(WIN32)
    FetchContent_Declare(glfw URL https://github.com/glfw/glfw/archive/refs/tags/3.3.8.zip)
    FetchContent_MakeAvailable(glfw)
endif()

# Linux specific dependencies
if(UNIX)
    # Sirf unhi libraries ko link karo jo system mein asani se mil rahi hain
    # Prometheus ko CI environment ke liye filhal comment out ya remove kar do
    target_link_libraries(lumina_engine PRIVATE 
        lumina_core 
        pthread 
        ${ROCKSDB_LIB} 
        rdkafka++
    )
else()
    target_link_libraries(lumina_engine PRIVATE lumina_core)
endif()

# Include directories
include_directories(
    ${asio_SOURCE_DIR}/asio/include
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
    ${httplib_SOURCE_DIR}
    ${json_SOURCE_DIR}/include
    ${prometheus-cpp_SOURCE_DIR}/core/include
    ${prometheus-cpp_SOURCE_DIR}/pull/include
    include
    common
)

# Core Library
add_library(lumina_core STATIC src/OrderBook.cpp src/MatchingEngine.cpp src/PersistenceManager.cpp)
target_link_libraries(lumina_core PUBLIC nlohmann_json::nlohmann_json)

# Engine Service
add_executable(lumina_engine src/main.cpp)
if(UNIX)
    target_link_libraries(lumina_engine PRIVATE lumina_core pthread ${ROCKSDB_LIB} rdkafka++ prometheus-cpp::core prometheus-cpp::pull)
else()
    target_link_libraries(lumina_engine PRIVATE lumina_core)
endif()

# Gateway Service
add_executable(lumina_gateway src/ApiGateway.cpp)
target_link_libraries(lumina_gateway PRIVATE lumina_core httplib::httplib nlohmann_json::nlohmann_json)
if(UNIX)
    target_link_libraries(lumina_gateway PRIVATE rdkafka++ pthread)
endif()

# Dashboard
if(WIN32)
    add_executable(lumina_dashboard dashboard/Dashboard.cpp ${imgui_SOURCE_DIR}/imgui.cpp ${imgui_SOURCE_DIR}/imgui_draw.cpp ${imgui_SOURCE_DIR}/imgui_tables.cpp ${imgui_SOURCE_DIR}/imgui_widgets.cpp ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
    target_link_libraries(lumina_dashboard PRIVATE lumina_core glfw opengl32)
endif()
