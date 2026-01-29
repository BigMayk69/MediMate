cmake_minimum_required(VERSION 3.15)
project(MediCore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Fetch external libraries
include(FetchContent)

# nlohmann/json - header-only JSON library
FetchContent_Declare(json
  URL https://github.com/nlohmann/json/releases/download/v3.11.2/json.tar.xz
)
FetchContent_MakeAvailable(json)

# cpp-httplib - header-only HTTP library
FetchContent_Declare(cpp-httplib
  URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.11.4.tar.gz
)
FetchContent_MakeAvailable(cpp-httplib)

# Compiler flags
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(include)

# Source files
set(CORE_SOURCES
    src/engine.cpp
    src/prescription.cpp
    src/medicine.cpp
    src/dosage.cpp
    src/symptom.cpp
    src/conflict.cpp
    src/rules.cpp
)

# API sources
set(API_SOURCES
    api/server.cpp
    api/routes.cpp
    api/serializer.cpp
)

# Core library
add_library(medicore STATIC ${CORE_SOURCES})
target_include_directories(medicore PUBLIC include)
target_link_libraries(medicore PUBLIC nlohmann_json::nlohmann_json)
if(MINGW)
  target_link_libraries(medicore PUBLIC ws2_32 wsock32 winmm winpthread)
  target_compile_options(medicore PUBLIC -pthread)
endif()

# Executable
add_executable(medicore_server ${API_SOURCES})
target_link_libraries(medicore_server medicore)
target_link_libraries(medicore_server nlohmann_json::nlohmann_json)
target_link_libraries(medicore_server httplib::httplib)
if(MINGW)
  target_link_libraries(medicore_server ws2_32 wsock32 winmm winpthread)
  target_compile_options(medicore_server PUBLIC -pthread)
endif()

# Tests
enable_testing()

# Test executables
add_executable(test_engine tests/test_engine.cpp)
target_link_libraries(test_engine medicore)
add_test(NAME EngineTests COMMAND test_engine)

add_executable(test_conflicts tests/test_conflicts.cpp)
target_link_libraries(test_conflicts medicore)
add_test(NAME ConflictTests COMMAND test_conflicts)

# Installation
install(TARGETS medicore medicore_server
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)

install(DIRECTORY include/ DESTINATION include)
install(FILES data/rules.json DESTINATION share/medicore)

# Print configuration
message(STATUS "MediCore Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
