#include <iostream>
#include "SlidingPuzzleApp.h"
#include "SlidingPuzzleSolver.h"

int main() {

    //easy
    // SlidingPuzzleApp app(3, 5);
    // app.run();
    //hard
    SlidingPuzzleApp app2(3, 5000);
    app2.run();


    //test for Manhattan Distance function
    // SlidingPuzzleSolver solver(3);
    // int test = solver.manhattanDistance("1234567_8");
    // std::cout << test << "\n";

    // SlidingPuzzleSolver solver(3);
    // solver.generateBoard(7);
    // std::string test = solver.getStartingBoard();
    // std::cout << "Starting board after swapping: " << test;
    return 0;
}
