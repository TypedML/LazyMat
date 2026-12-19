cmake_minimum_required(VERSION 3.20)
project(LazyMat
    VERSION 0.0.1
    DESCRIPTION "Generic Lazy Matrix"
    LANGUAGES CXX
)

option(LAZYMAT_BUILD_APP "Build the LazyMat executable" ON)
option(LAZYMAT_BUILD_TESTS "Build the LazyMat tests" ON)
option(LAZYMAT_WERROR "Treat project compiler warnings as errors" OFF)
option(LAZYMAT_ENABLE_COVERAGE "Instrument tests for coverage" OFF)
option(LAZYMAT_ENABLE_ASAN "Build tests with AddressSanitizer" OFF)

# Language standard is a contract input so CI can prove each supported version.
set(LAZYMAT_CXX_STANDARD "17" CACHE STRING
    "C++ standard used to build LazyMat (17, 20, or 23)")
set_property(CACHE LAZYMAT_CXX_STANDARD PROPERTY STRINGS 17 20 23)
if(NOT LAZYMAT_CXX_STANDARD MATCHES "^(17|20|23)$")
    message(FATAL_ERROR
        "LAZYMAT_CXX_STANDARD must be 17, 20, or 23 (got '${LAZYMAT_CXX_STANDARD}')")
endif()

set(CMAKE_CXX_STANDARD ${LAZYMAT_CXX_STANDARD})
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find OpenMP and configure it if available
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    message(STATUS "OpenMP found. Version: ${OpenMP_CXX_VERSION}")
    set(HAVE_OPENMP TRUE)
    add_compile_definitions(HAVE_OPENMP)
endif()

# Project-wide warning contract. Kept as an interface target so third-party
# targets (e.g. GoogleTest) are never built with warnings-as-errors.
add_library(lazymat_warnings INTERFACE)
foreach(warning -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor -Wold-style-cast -Wcast-align)
    target_compile_options(lazymat_warnings INTERFACE
        "$<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:${warning}>")
endforeach()
if(LAZYMAT_WERROR)
    target_compile_options(lazymat_warnings INTERFACE
        "$<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-Werror>")
endif()

# Add source and include directories
file(GLOB_RECURSE SRC_FILES src/*.cpp)

# Add library target
add_library(standard_lib INTERFACE)
target_include_directories(standard_lib INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:include/lazymat>")
set_target_properties(standard_lib PROPERTIES EXPORT_NAME lazymat)
target_link_libraries(standard_lib INTERFACE $<BUILD_INTERFACE:lazymat_warnings>)

if(LAZYMAT_ENABLE_COVERAGE)
    target_compile_options(standard_lib INTERFACE
        "$<BUILD_INTERFACE:--coverage>" "$<BUILD_INTERFACE:-O0>"
        "$<BUILD_INTERFACE:-g>")
    target_link_options(standard_lib INTERFACE "$<BUILD_INTERFACE:--coverage>")
endif()

if(LAZYMAT_ENABLE_ASAN)
    target_compile_options(standard_lib INTERFACE
        "$<BUILD_INTERFACE:$<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-fsanitize=address>>"
        "$<BUILD_INTERFACE:$<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang,AppleClang>:-fno-omit-frame-pointer>>")
    target_link_options(standard_lib INTERFACE
        "$<BUILD_INTERFACE:$<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-fsanitize=address>>")
endif()

if(LAZYMAT_BUILD_APP)
    add_executable(${PROJECT_NAME} ${SRC_FILES})
    target_include_directories(${PROJECT_NAME} PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:include/lazymat>")
    target_compile_definitions(${PROJECT_NAME} PRIVATE $<$<CONFIG:Debug>:DEBUG>)
    target_link_libraries(${PROJECT_NAME} PRIVATE standard_lib)
    set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

    # Link OpenMP if available
    if(OpenMP_CXX_FOUND)
        target_link_libraries(${PROJECT_NAME} PUBLIC OpenMP::OpenMP_CXX)
    endif()
endif()

# Add GoogleTest. CI checkouts do not contain the ignored lib/ tree, so fall
# back to a pinned release instead of requiring a vendored copy.
if(LAZYMAT_BUILD_TESTS)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lib/googletest/CMakeLists.txt")
        add_subdirectory(lib/googletest)
    else()
        message(STATUS "googletest not vendored; fetching v1.14.0")
        include(FetchContent)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(googletest)
    endif()

    # Add test directory
    enable_testing()

    # Add tests directory with array_test target
    add_subdirectory(test)
endif()


# Package configuration
set(CPACK_PACKAGE_NAME "lazymat")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_VENDOR "LazyMat")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "LazyMat")

# Add component-based installation
set(CPACK_COMPONENTS_ALL libraries headers documentation)
set(CPACK_COMPONENT_LIBRARIES_DISPLAY_NAME "LazyMat Libraries")
set(CPACK_COMPONENT_HEADERS_DISPLAY_NAME "C++ Headers")
set(CPACK_COMPONENT_DOCUMENTATION_DISPLAY_NAME "Documentation")

# Installation configuration
install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION bin COMPONENT libraries
        LIBRARY DESTINATION lib COMPONENT libraries
        ARCHIVE DESTINATION lib COMPONENT libraries)

install(TARGETS standard_lib
        EXPORT LazyMatTargets
        COMPONENT libraries)

install(EXPORT LazyMatTargets
        FILE LazyMatTargets.cmake
        NAMESPACE LazyMat::
        DESTINATION lib/cmake/LazyMat
        COMPONENT libraries)

install(DIRECTORY include/
        DESTINATION include/lazymat
        COMPONENT headers
        FILES_MATCHING PATTERN "*.hpp")

# Install documentation if Doxygen is found
if(DOXYGEN_FOUND)
    install(DIRECTORY ${CMAKE_BINARY_DIR}/docs/
            DESTINATION share/doc/lazymat
            COMPONENT documentation)
endif()

# Generator specific configuration
if(WIN32)
    set(CPACK_GENERATOR "NSIS;ZIP")
    set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
    set(CPACK_NSIS_PACKAGE_NAME "LazyMat ${PROJECT_VERSION}")
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop;TGZ")
else()
    set(CPACK_GENERATOR "TGZ;DEB")
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "LazyMat Team")
    set(CPACK_DEBIAN_PACKAGE_DEPENDS "libomp-dev")
endif()

# VCPKG configuration
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vcpkg.json")
    set(VCPKG_MANIFEST_MODE ON)
    set(VCPKG_MANIFEST_INSTALL ON)
endif()

include(CPack)

# Doxygen

# look for Doxygen package
find_package(Doxygen)

if(DOXYGEN_FOUND)
    # set input and output files
    set(DOXYGEN_IN ${CMAKE_CURRENT_SOURCE_DIR}/docs_doxy/Doxyfile.in)
    set(DOXYGEN_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile.out)

    # request to configure the file
    configure_file(${DOXYGEN_IN} ${DOXYGEN_OUT} @ONLY)
    message("Doxygen build started")

    # Note: do not put "ALL" - this builds docs together with application EVERY TIME!
    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_OUT}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Generating API documentation with Doxygen"
        VERBATIM)
else(DOXYGEN_FOUND)
    message("Doxygen need to be installed to generate the doxygen documentation")
endif(DOXYGEN_FOUND)

include(CMakePackageConfigHelpers)

# Generate version file
write_basic_package_version_file(
    "${CMAKE_BINARY_DIR}/LazyMatConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# Configure config file
configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/LazyMatConfig.cmake.in"
    "${CMAKE_BINARY_DIR}/LazyMatConfig.cmake"
    INSTALL_DESTINATION lib/cmake/LazyMat
)

# Install config files
install(FILES
    "${CMAKE_BINARY_DIR}/LazyMatConfig.cmake"
    "${CMAKE_BINARY_DIR}/LazyMatConfigVersion.cmake"
    DESTINATION lib/cmake/LazyMat
)
