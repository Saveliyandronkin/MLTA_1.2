cmake_minimum_required(VERSION 3.16)
project(MLTA_1.2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
qt_standard_project_setup()

# Указываем, где искать заголовочные файлы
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
    include/token.h
    include/ast.h
    include/parser.h
    include/evaluator.h
    include/helpwindow.h
    include/tokenizer.h
    include/variable_extractor.h
    include/truth_table.h
    include/mainwindow.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Widgets
)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)