cmake_minimum_required(VERSION 3.15)
project(HotelSO C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS ON)

# Flagi kompilatora
add_compile_options(-Wall -Wextra -pthread)

# Automatycznie zbiera wszystkie wspólne pliki pomocnicze (.c oraz .cpp) z folderu src/utils
file(GLOB_RECURSE UTILS "src/utils/*.c" "src/utils/*.cpp")

# Lista wszystkich ról (każda skompiluje się do osobnego pliku wykonywalnego pod fork + exec)
set(ROLES main kierownik recepcja obsluga_pieter obsluga_tech kucharz klient)

foreach(ROLE ${ROLES})
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/${ROLE}.c")
        add_executable(${ROLE} "src/${ROLE}.c" ${UTILS})
        target_include_directories(${ROLE} PRIVATE include)
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/${ROLE}.cpp")
        add_executable(${ROLE} "src/${ROLE}.cpp" ${UTILS})
        target_include_directories(${ROLE} PRIVATE include)
    endif()
endforeach()