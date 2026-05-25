cmake_minimum_required(VERSION 3.16)
project(MLTA_1.2)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    message(STATUS "Сборка для Windows (MinGW64)")
    set(PLATFORM "windows")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(STATUS "Сборка для Linux")
    set(PLATFORM "linux")
else()
    message(STATUS "Сборка для неизвестной платформы: ${CMAKE_SYSTEM_NAME}")
    set(PLATFORM "unknown")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(PLATFORM STREQUAL "windows")
    set(CMAKE_PREFIX_PATH /usr/x86_64-w64-mingw32/sys-root/mingw)
    find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
    qt_standard_project_setup()
elseif(PLATFORM STREQUAL "linux")
    find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
    qt_standard_project_setup()
else()
    find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
    qt_standard_project_setup()
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/helpwindow.cpp
    src/tokenizer.cpp
    src/parser.cpp
    src/ast.cpp
    src/evaluator.cpp
    src/variable_extractor.cpp
    src/truth_table.cpp
)

set(HEADERS
    include/ast.h
    include/evaluator.h
    include/helpwindow.h
    include/mainwindow.h
    include/parser.h
    include/token.h
    include/tokenizer.h
    include/truth_table.h
    include/variable_extractor.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Widgets
)

message(STATUS "========================================")
message(STATUS "Конфигурация сборки:")
message(STATUS "  Платформа: ${PLATFORM}")
message(STATUS "  Система: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Процессор: ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "  Компилятор C: ${CMAKE_C_COMPILER}")
message(STATUS "  Компилятор C++: ${CMAKE_CXX_COMPILER}")
message(STATUS "  Папка сборки: ${CMAKE_BINARY_DIR}")
message(STATUS "========================================")