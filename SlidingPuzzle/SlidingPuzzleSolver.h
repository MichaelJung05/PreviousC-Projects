//
// Created by lolmi on 5/19/2025.
//

//This class stores the data and also solves the 3x3 puzzle solver
#ifndef SLIDINGPUZZLESOLVER_H
#define SLIDINGPUZZLESOLVER_H
#include "Node.h"
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <random>

/**
    Variation of Dijkstra's that uses a heuristic function (estimate how far away from the goal we are
    Admissable h(A,B) < cost(B,C) + h(B,C)
    Manhattan heuristic - only move horizontally or vertically
    Every time a tile is moved, 1 is added to the cost. Choose the tile with the lowest  f(n)
    f(n) = g(n) + h(n)
    g(n) - cost from start (distance from start/how many steps we already made)
    h(n) is estimate, (Manhattan heuristic)
    Explore the neighbor of the empty square with the lowest f(n)
    The graph consists of each possible state of the board, the squares are not the graphs
    The nodes are the possible board states. f(n) is calculated for the node/board. This means h(n)/MD for node/board
    is the sum of the MDs for each tile in the board
    I decided to combine the model (data) and solver in one class to reduce the amount of objects
*/
class SlidingPuzzleSolver {
    private:
    int dimension;
    //the default and goal board assumes its a 3x3. The generateBoard function scrambles this.
    std::string startingBoard = "12345678_";
    std::string goalBoard = "12345678_";
    /*this vector stores the path (each step of solving the puzzle). I chose to use an unordered map to keep track of where a board
    came from. Every time I push a board/node to my map, the path is being built, where the key is the successor board and value is predecessor board
    */
    std::vector<std::string> path;
    //stores the number of states explored
    int numStatesExplored = 0;
    //unordered set to store visited board states
    std::unordered_set<std::string> visitedStates;

    public:
    //Constructor with dimension parameter
    SlidingPuzzleSolver(int dimension);

    //returns the indices of valid squares/tiles/neighbors that could be swapped with the empty tile
    std::vector<int> getValidNeighbors(int emptyTileIndex);

    //The h(n)/Manhattan heuristic for a board state is the sum of the individual Manhattan distances of each tile.
    //sums up the Manhattan distance for each tile in the board and returns it.
    int manhattanDistance(std::string board);

    /*The Manhattan Distance heuristic only calculates how many horizontal/vertical moves a square needs to be moved
     to be placed in its correct position. However the manhattan distance heuristic does not consider the fact that
     some boards require more steps to reach the goal board than others since it doesn’t consider the empty square.
     If there are two tiles in the same row/column and reversed, at least 2 more steps are needed to reach the goal
     board since the empty square has to be swapped with a tile to move it. TLDR, Manhattan Distance underestimates the
     number of moves needed to the goal board. I found the formula for the linear conflict heuristic to be
    (sum of the minimum number of tiles needed to remove the linear conflict)*2 + Manhattan Distance
    */
    int linearConflict(std::string board);

    //Returns f(n) = g(n) + h(n) for each node (possible board states when a move is made). In this case h(n) is
    //Manhattan Distance and linear conflict heuristic
    //Parameter: Takes in a Node object
    //Returns the sum of the Node's g value and manhattanDistance calculated from the Node's board.I ended up not using this function
    //and instead decided to calculate the g and f values inside my A* function and pass those values in the constructor for a Node to create it.
    int f(const Node& node);

    /*For now I will use cost from start and Manhattan heuristic
    For my function I decided to use a priority queue in the form of a min heap for my open list, which contains
    nodes that need to be checked. Since min heaps reheapify nodes when I pop/push it, it is perfect
    I decided to use an unordered set visitedStates for my closed list, which contains the nodes that have
    been evaulated. Since unordered sets only include unique items, it is perfect.
    To reconstruct the path I decided to use an unordered map for now.
    function call example aStar("1234_6758",). Maybe reconsider the parameters.
    */
    void aStar(std::string start);

    void generateBoard(int numberOfSwaps);
    const std::string& getBoard() const;
    const std::vector<std::string>& getPath() const;
    int getNumberOfStepsExplored() const;
};



#endif //SLIDINGPUZZLESOLVER_H
