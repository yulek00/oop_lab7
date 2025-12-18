cmake_minimum_required(VERSION 3.10)
project(lab7)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab7
    main.cpp
    src/NPC.cpp
    src/NPC_factory.cpp
    src/observer.cpp
    src/position.cpp
    src/visitor.cpp
    src/world.cpp
)

target_include_directories(lab7 PRIVATE include)
include_directories(include)

find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

add_executable(test_lab7
    tests/test.cpp
    src/position.cpp
    src/world.cpp
    src/NPC_factory.cpp
    src/NPC.cpp
    src/observer.cpp
    src/visitor.cpp 
)

target_include_directories(test_lab7 PRIVATE include)
target_link_libraries(test_lab7 PRIVATE ${GTEST_LIBRARIES} pthread)

enable_testing()
add_test(NAME lab7_tests COMMAND test_lab7)