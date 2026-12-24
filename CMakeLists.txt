cmake_minimum_required(VERSION 3.21)

project(WarmReader VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)

find_package(PkgConfig REQUIRED)
pkg_check_modules(MUPDF REQUIRED IMPORTED_TARGET mupdf)

# На Debian/Ubuntu libmupdf.a статическая: нужны ещё зависимости из
# Libs.private, а pkg_check_modules не умеет pkg-config --static.
find_library(MUPDF_LIBRARY NAMES mupdf REQUIRED)
if(MUPDF_LIBRARY MATCHES "\\.a$")
    execute_process(
        COMMAND ${PKG_CONFIG_EXECUTABLE} --libs --static mupdf
        OUTPUT_VARIABLE MUPDF_STATIC_LIBS
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE MUPDF_STATIC_RESULT
    )
    if(NOT MUPDF_STATIC_RESULT EQUAL 0)
        message(FATAL_ERROR "pkg-config --libs --static mupdf failed")
    endif()
    separate_arguments(MUPDF_STATIC_LIBS UNIX_COMMAND "${MUPDF_STATIC_LIBS}")
    # В mupdf.pc забыт harfbuzz (нужен html-layout.o при fz_register_document_handlers).
    pkg_check_modules(HARFBUZZ REQUIRED IMPORTED_TARGET harfbuzz)
endif()

qt_add_executable(warmreader
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/pdf/fz.cpp
    src/pdf/fz.h
    src/pdf/renderer.cpp
    src/pdf/renderer.h
)

target_include_directories(warmreader PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_options(warmreader PRIVATE -Wall -Wextra)

target_link_libraries(warmreader PRIVATE
    Qt6::Widgets
    PkgConfig::MUPDF
)

if(MUPDF_LIBRARY MATCHES "\\.a$")
    target_link_libraries(warmreader PRIVATE ${MUPDF_STATIC_LIBS} PkgConfig::HARFBUZZ)
endif()
