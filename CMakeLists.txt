cmake_minimum_required(VERSION 3.18)
project(redshift_port LANGUAGES CXX)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
set(redshift_revision ba4b5cacefbf270a331be3bf2bcc3bb0b908fbbb)
set(redshift_sha256 5ae224c13306c30b4b42ed148f3a24df8d95f3b74371573ff73cd6afea3eb8a6)
set(REDSHIFT_ARCHIVE "https://codeload.github.com/cpp-port/collection-redshift/tar.gz/${redshift_revision}"
    CACHE STRING "Pinned cpp-port Redshift source archive URL or local file")
# The source project has its own legacy build. Only populate its source here.
FetchContent_Declare(redshift_collection URL "${REDSHIFT_ARCHIVE}" URL_HASH "SHA256=${redshift_sha256}"
    SOURCE_SUBDIR unused)
FetchContent_MakeAvailable(redshift_collection)
set(source "${redshift_collection_SOURCE_DIR}")
set(backend_headers "${CMAKE_CURRENT_BINARY_DIR}/backend-headers")
foreach(header IN ITEMS gamma-randr.h gamma-quartz.h)
    configure_file("${source}/${header}" "${backend_headers}/redshift/${header}" COPYONLY)
endforeach()

set(x11_default OFF)
if(DEFINED HAS_X11)
    set(x11_default "${HAS_X11}")
elseif(DEFINED WITH_X11)
    set(x11_default "${WITH_X11}")
elseif(CMAKE_SYSTEM_NAME MATCHES "^(Linux|FreeBSD|OpenBSD|SunOS)$")
    set(x11_default ON)
endif()
option(REDSHIFT_X11 "Compile the X11 RandR gamma backend" "${x11_default}")

add_library(redshift SHARED "${source}/redshift.cpp" "${source}/colorramp.cpp")
add_library(Redshift::Redshift ALIAS redshift)
add_custom_target(redshift_build DEPENDS redshift)
target_compile_features(redshift PRIVATE cxx_std_20)
target_compile_definitions(redshift PRIVATE _redshift_project)
target_include_directories(redshift PRIVATE "${backend_headers}" PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:include>")

if(WIN32)
    target_sources(redshift PRIVATE "${source}/gamma-w32gdi.cpp")
    target_link_libraries(redshift PRIVATE gdi32 user32)
    set_target_properties(redshift PROPERTIES PREFIX "")
elseif(APPLE)
    find_library(application_services ApplicationServices REQUIRED)
    target_sources(redshift PRIVATE "${source}/gamma-quartz.cpp")
    target_compile_definitions(redshift PRIVATE MACOS)
    target_link_libraries(redshift PRIVATE "${application_services}")
    set_target_properties(redshift PROPERTIES INSTALL_NAME_DIR "@rpath")
    install(TARGETS redshift LIBRARY DESTINATION library)
elseif(REDSHIFT_X11 AND CMAKE_SYSTEM_NAME MATCHES "^(Linux|FreeBSD|OpenBSD|SunOS)$")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(RANDR REQUIRED IMPORTED_TARGET xcb xcb-randr)
    target_sources(redshift PRIVATE "${source}/gamma-randr.cpp")
    target_compile_definitions(redshift PRIVATE HAS_X11
        "$<$<PLATFORM_ID:Linux>:LINUX>"
        "$<$<PLATFORM_ID:FreeBSD>:FREEBSD>"
        "$<$<PLATFORM_ID:OpenBSD>:OPENBSD>"
        "$<$<PLATFORM_ID:SunOS>:__SUNOS__>")
    target_link_libraries(redshift PRIVATE PkgConfig::RANDR)
else()
    target_sources(redshift PRIVATE "${source}/gamma-unsupported.cpp")
endif()

if(UNIX AND NOT APPLE)
    set_target_properties(redshift PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE INSTALL_RPATH "$ORIGIN")
endif()
install(TARGETS redshift RUNTIME DESTINATION binary LIBRARY DESTINATION binary ARCHIVE DESTINATION library)
if(MSVC)
    install(FILES "$<TARGET_PDB_FILE:redshift>" DESTINATION binary CONFIGURATIONS Debug OPTIONAL)
endif()
install(DIRECTORY include/redshift DESTINATION include)
