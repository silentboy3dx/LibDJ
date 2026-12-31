cmake_minimum_required(VERSION 4.0)
project(LibDJ VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

add_library(LibDJ STATIC
       src/library.cpp
)

if(WIN32)
    target_compile_definitions(LibDJ PRIVATE PLATFORM_WINDOWS)
    set(PLATFORM_WINDOWS On)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(LibDJ PRIVATE PLATFORM_LINUX)
    set(PLATFORM_LINUX On)
endif()

target_include_directories(${PROJECT_NAME}
	PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/public>
        $<INSTALL_INTERFACE:include>
        PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/private>
)

target_compile_definitions(${PROJECT_NAME} PUBLIC LIBOS_EXPORTS)

if (SPARKLE_SUPERBUILD)
    message(STATUS "❤️  ${PROJECT_NAME} USING Superbuild")
endif()

include(GNUInstallDirs)

install(DIRECTORY include/public/LibDJ
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(TARGETS
        LibDJ
        EXPORT LibDJTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT LibDJTargets
        FILE LibDJTargets.cmake
	NAMESPACE LibDJ::
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LibDJ
)

include(CMakePackageConfigHelpers)

configure_package_config_file(
	${CMAKE_CURRENT_SOURCE_DIR}/cmake/LibDJConfig.cmake.in
	${CMAKE_CURRENT_BINARY_DIR}/LibDJConfig.cmake
	INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LibDJ
)

install(FILES
	${CMAKE_CURRENT_BINARY_DIR}/LibDJConfig.cmake
	DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LibDJ
)
