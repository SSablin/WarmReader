cmake_minimum_required(VERSION 3.21)

project(WarmReader VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets)

find_program(LRELEASE_EXECUTABLE NAMES lrelease lrelease6 HINTS /usr/lib/qt6/bin)
if(NOT LRELEASE_EXECUTABLE)
    message(FATAL_ERROR "lrelease not found. Install qt6-l10n-tools (Debian/Ubuntu) or qt6-tools (Arch).")
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(MUPDF REQUIRED IMPORTED_TARGET mupdf)

# On Debian/Ubuntu libmupdf.a is static: it also needs its Libs.private
# dependencies, and pkg_check_modules cannot pass pkg-config --static.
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
    # mupdf.pc forgets harfbuzz (needed by html-layout.o in fz_register_document_handlers).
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

file(GLOB TRANSLATION_PO_FILES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/translations/*.po
)

set(TRANSLATION_QM_FILES)
foreach(po_file IN LISTS TRANSLATION_PO_FILES)
    get_filename_component(po_name "${po_file}" NAME_WE)
    set(qm_file "${CMAKE_CURRENT_BINARY_DIR}/translations/${po_name}.qm")
    add_custom_command(
        OUTPUT "${qm_file}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/translations"
        COMMAND ${LRELEASE_EXECUTABLE} "${po_file}" -qm "${qm_file}"
        DEPENDS "${po_file}"
        COMMENT "Compiling translation ${po_name}.qm"
        VERBATIM
    )
    list(APPEND TRANSLATION_QM_FILES "${qm_file}")
endforeach()

add_custom_target(warmreader_translations ALL DEPENDS ${TRANSLATION_QM_FILES})
add_dependencies(warmreader warmreader_translations)

install(TARGETS warmreader RUNTIME DESTINATION bin)
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/translations/
    DESTINATION bin/translations
    FILES_MATCHING PATTERN "*.qm"
)
