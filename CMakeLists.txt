# CMake minimum version. Change range if using unsupported CMake version.
cmake_minimum_required(VERSION 3.14...3.27)

# Project name, description, and language (C vs. CPP).
project(milestone1
	DESCRIPTION "milestone1"
    LANGUAGES CXX)

# Set C++ version to use.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch JSON parsing library from GitHub(R).
include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)

# Declare the executable, and its name.
add_executable(milestone1)

# Glob all files ending in `.cpp` and compile them together.
file(GLOB SRC *.cpp)
target_sources(milestone1 PRIVATE ${SRC}
)

# Link external libraries (JSON library) to the executable.
target_link_libraries(milestone1 PRIVATE
	nlohmann_json::nlohmann_json
)

# Copy `.json` files into the build directory (Windows-safe)
file(GLOB JSON_FILES "${CMAKE_SOURCE_DIR}/*.json")

if(JSON_FILES)
    add_custom_command(
        TARGET milestone1 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${JSON_FILES}
                $<TARGET_FILE_DIR:milestone1>
    )
endif()