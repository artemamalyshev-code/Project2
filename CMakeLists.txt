cmake_minimum_required(VERSION 3.14)

project(NotesManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(app
    main.cpp
    notes.cpp
)

add_executable(notes_tests
    tests/tests.cpp
    notes.cpp
)

enable_testing()

add_test(NAME notes_tests COMMAND notes_tests)