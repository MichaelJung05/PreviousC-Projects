cmake_minimum_required(VERSION 3.14)
project(Auto_Correct_ish_Heapsort_)

include(FetchContent)
FetchContent_Declare(
        malena
        GIT_REPOSITORY https://github.com/daversmith/Malena.git
        GIT_TAG v0.2.3
)
FetchContent_MakeAvailable(malena)

add_executable(${PROJECT_NAME}
        main.cpp
        FileReader.cpp
        FileReader.h
        Heap.cpp
        Heap.h
        Word.cpp
        Word.h
        WordSort.cpp
        WordSort.h
        AutoCorrectApp.cpp
        AutoCorrectApp.h
        BoxWithText.cpp
        BoxWithText.h
        TextSetter.cpp
        TextSetter.h
)

target_link_libraries(${PROJECT_NAME} PRIVATE Malena::Malena)