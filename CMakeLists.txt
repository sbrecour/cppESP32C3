cmake_minimum_required(VERSION 3.16)
project(Sturzerkennung LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Library fall ----
add_library(fall
    src/measurement.cpp
    src/line.cpp
    src/filesource.cpp
    src/impactdetector.cpp
    src/phasedetector.cpp
    src/log.cpp
    src/alarmsequence.cpp
    src/factory.cpp
)
target_include_directories(fall PUBLIC include)

if(MSVC)
    target_compile_options(fall PRIVATE /W4)
else()
    target_compile_options(fall PRIVATE -Wall -Wextra)
endif()

# ---- Tests ----
enable_testing()

add_executable(test_header tests/test_header.cpp)
target_link_libraries(test_header PRIVATE fall)
add_test(NAME test_header COMMAND test_header)
