cmake_minimum_required(VERSION 3.16)
project(Sturzerkennung LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Bibliothek sturz ----
add_library(sturz
    src/messwert.cpp
    src/zeile.cpp
    src/dateiquelle.cpp
    src/aufprallerkennung.cpp
    src/phasenerkennung.cpp
    src/protokoll.cpp
    src/alarmablauf.cpp
    src/fabrik.cpp
        tests/test_header.cpp
        src/messwert.cpp
        include/sturz/messwert.h
        include/sturz/zustand.h
        include/sturz/zeile.h
        include/sturz/messquelle.h
        include/sturz/dateiquelle.h
        include/sturz/erkennungsverfahren.h
        include/sturz/aufprallerkennung.h
        include/sturz/phasenerkennung.h
        include/sturz/fabrik.h
        include/sturz/benachrichtigung.h
        include/sturz/protokoll.h
        include/sturz/alarmablauf.h
        src/zeile.cpp
        src/dateiquelle.cpp
        src/aufprallerkennung.cpp
        src/phasenerkennung.cpp
        src/protokoll.cpp
        src/alarmablauf.cpp
        src/fabrik.cpp
)
target_include_directories(sturz PUBLIC include)

if(MSVC)
    target_compile_options(sturz PRIVATE /W4)
else()
    target_compile_options(sturz PRIVATE -Wall -Wextra)
endif()

# ---- Tests ----
enable_testing()

add_executable(test_header tests/test_header.cpp)
target_link_libraries(test_header PRIVATE sturz)
add_test(NAME test_header COMMAND test_header)
