cmake_minimum_required(VERSION 3.20)
project(BlackScholesEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

include_directories(include)

add_library(bsengine
    src/BlackScholes.cpp
    src/Greeks.cpp
    src/ImpliedVol.cpp
    src/MonteCarlo.cpp
    src/PDESolver.cpp
    src/Utils.cpp
)

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE bsengine)

enable_testing()
find_package(GTest QUIET)
if(GTest_FOUND)
    add_executable(tests
        tests/test_pricing.cpp
        tests/test_iv.cpp
        tests/test_mc.cpp
        tests/test_pde.cpp
    )
    target_link_libraries(tests PRIVATE bsengine GTest::gtest GTest::gtest_main)
    add_test(NAME UnitTests COMMAND tests)
endif()
