cmake_minimum_required(VERSION 3.14)
project(StephenMinesweeper_Backtracking)

include(FetchContent)
FetchContent_Declare(
        malena
        GIT_REPOSITORY https://github.com/daversmith/Malena.git
        GIT_TAG v0.2.4
)
FetchContent_MakeAvailable(malena)

add_executable(StephenMinesweeper_Backtracking
        main.cpp
        MinesweeperApp.cpp
        MinesweeperApp.h
        Node.cpp
        Node.h
        Backtracking.cpp
        Backtracking.h
        Model.cpp
        Model.h
)

target_link_libraries(StephenMinesweeper_Backtracking PRIVATE Malena::Malena)