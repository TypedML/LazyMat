enable_testing()

# Find all test files
file(GLOB TEST_SOURCES "*.cpp")

# Create test targets for each test file
foreach(TEST_SOURCE ${TEST_SOURCES})
    get_filename_component(TEST_NAME ${TEST_SOURCE} NAME_WE)
    add_executable(${TEST_NAME} ${TEST_SOURCE})
    target_compile_definitions(${TEST_NAME} PRIVATE
        LAZYMAT_CXX_STANDARD=${LAZYMAT_CXX_STANDARD}
        $<$<CONFIG:Debug>:DEBUG>)
    target_link_libraries(${TEST_NAME}
        PRIVATE
        standard_lib
        gtest_main
    )
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
    set_tests_properties(${TEST_NAME} PROPERTIES LABELS "unit")
endforeach()

# Build-contract probes configure the project from the outside; keeping them
# in CTest means the same assertion runs locally and in CI.
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_test(
        NAME build_contract
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/ci/test_build_contract.py)
    set_tests_properties(build_contract PROPERTIES LABELS "build-contract")

    add_test(
        NAME package_contract
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/ci/test_package.py)
    set_tests_properties(package_contract PROPERTIES LABELS "package")
endif()
