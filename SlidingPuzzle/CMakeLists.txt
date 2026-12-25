cmake_minimum_required(VERSION 3.14)
project(SlidingPuzzle)

include(FetchContent)
FetchContent_Declare(
        malena
        GIT_REPOSITORY https://github.com/daversmith/Malena.git
        GIT_TAG v0.2.5
)
FetchContent_MakeAvailable(malena)

add_executable(${PROJECT_NAME}
        main.cpp
        SlidingPuzzleApp.cpp
        SlidingPuzzleApp.h
        Node.h
        SlidingPuzzleSolver.cpp
        SlidingPuzzleSolver.h
)

target_link_libraries(${PROJECT_NAME} PRIVATE Malena::Malena)