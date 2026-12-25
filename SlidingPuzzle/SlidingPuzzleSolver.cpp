//
// Created by lolmi on 5/19/2025.
//

#include "SlidingPuzzleSolver.h"
#include <iostream>

//This constructor takes in the parameter for the dimension of the board
SlidingPuzzleSolver::SlidingPuzzleSolver(int dimension) : dimension(dimension) {}

/*I created this helper function to get the indexes of the valid neighbors of the empty tile. Since the board is is a string, I passed in
 *the index of the empty tile/block/square and converted essentially a 1D array coordinate to a 2D array coordinate. The
 *return type of this function is a vector of the valid neighbor indexes found in clockwise order (up, right, down, left.
 *12345678_
 * 1 2 3
 * 4 5 6
 * 7 8 _
*/
std::vector<int> SlidingPuzzleSolver::getValidNeighbors(int emptyTileIndex) {
    std::vector<int> validNeighbors;
    int row = emptyTileIndex / dimension;
    int col = emptyTileIndex % dimension;
    int boardBoundary = dimension - 1;
    if(row > 0) {
        validNeighbors.push_back(emptyTileIndex - dimension);
    }
    if(col < boardBoundary) {
        validNeighbors.push_back(emptyTileIndex + 1);
    }
    if(row < boardBoundary) {
        validNeighbors.push_back(emptyTileIndex + dimension);
    }
    if(col > 0) {
        validNeighbors.push_back(emptyTileIndex - 1);
    }
    return validNeighbors;
}

//Sums up the Manhattan distance for each tile in the board and returns it.
//I loop through each index of the string and since the row and col of the board are 0 indexed, I
//converted the character such as '1' to the right integer value by subtracting '1' since tile 1 is the 0th tile and should
//have the coordinate [0][0] which is row=0, col=0.
//To get the row and col values for the index in the string I used the formula i/3 and i%3 respectively. For example, the tile in
//index 0 of the string should be the in the upper left corner.
//I get the manhattan distance by finding the abs value of the different between row/col based on the index the tile is in
//and the goal row/col based on the number at that index.
int SlidingPuzzleSolver::manhattanDistance(std::string board) {
    int totalMD = 0;
    for(int i = 0; i < board.size(); i++) {
        char curTile = board[i];
        int curRow = i /dimension;
        int curcol = i % dimension;
        int goalIndex = curTile - '1';
        int goalRow = goalIndex / dimension;
        int goalCol = goalIndex % dimension;
        if(curTile == '_') {
            continue;
        }
        totalMD = totalMD + abs(curcol - goalCol) + abs(curRow - goalRow);
    }
    return totalMD;
}

/*I checked each row and column of the string to see if there are two tiles that are reveresed. It turns out that the
 *minimum # of tiles that need to be removed to remove the linear conflict is the same as the # of linear conflicts in a row/col.
 *Calculates (sum of the minimum number of tiles needed to remove the linear conflict)*2 + Manhattan Distance
 * 1 2 3
 * 4 5 6
 * 7 8 _
 *Index #:        012345678
 * is the string "12345678_"
 * Row 0 = index 1-3, row 1 = index 3-5, row 2 = index 6-8
 * Col 0 = index (0,3,6), col 1 = index(1, 4, 7), col 2 = index(2,5,8)
*/
int SlidingPuzzleSolver::linearConflict(std::string board) {
    int MD = manhattanDistance(board);
    int numberofTilesNeededToRemoveLinearConflict = 0;

    for(int row = 0; row < dimension; row++) {
        for(int col = 0; col < dimension; col++) {
            for(int nextCol = col + 1; nextCol < dimension; nextCol++) {
                if(board[row * dimension + col] == '_' || board[row*dimension + nextCol] == '_'){
                    continue;
                }
                char leftNumberchar = board.at(row * dimension + col);
                int leftGoalRow = (leftNumberchar - '1') / dimension;
                int leftGoalCol = (leftNumberchar - '1') % dimension;
                char righNumberChar = board.at(row*dimension + nextCol);
                int rightGoalRow = (righNumberChar - '1') / dimension;
                int rightGoalCol = (righNumberChar - '1') % dimension;
                if(leftGoalRow == rightGoalRow && leftGoalCol > rightGoalCol) {
                    numberofTilesNeededToRemoveLinearConflict++;
                }
            }
        }
    }
    for(int col = 0; col < dimension; col++) {
        for(int row = 0; row < dimension; row++) {
            for(int nextRow = row + 1; nextRow < dimension; nextRow++) {
                if(board[row * dimension + col] == '_' || board[nextRow *dimension + col] == '_') {
                    continue;
                }
                char upNumberChar = board.at(row * dimension + col);
                int upGoalRow = (upNumberChar - '1') / dimension;
                int upGoalCol = (upNumberChar - '1') % dimension;
                char downNumberChar = board.at(nextRow * dimension + col);
                int downGoalRow = (downNumberChar - '1') / dimension;
                int downGoalCol = (downNumberChar - '1') % dimension;
                if((upGoalCol == col && downGoalCol == col) && upGoalRow > downGoalRow) {
                    numberofTilesNeededToRemoveLinearConflict++;
                }
            }
        }
    }
    return (numberofTilesNeededToRemoveLinearConflict) * 2 + MD;
}
//Finds f(n) = g(n) + h(n) for each node (possible board states when a move is made)
//Returns the sum of the Node's g value and linear conflict score which includes the Manhattan Distance score calculated from the Node's board
//I didn't use this function because I decided to use a constructor when creating new Nodes
int SlidingPuzzleSolver::f(const Node& node) {
    return node.g + linearConflict(node.board);
}

/*I designed my aStar function to use the built in priority queue as the min heap. I used a visitedStates unorderd set member
 *variable in the class to store the board that have been explored. I also thought about using an unordered map of a board and its g-score to
 *avoid pushing a duplicate board with a worse score in my min heap, but decided against it since I would never encounter the same board with a lower
 *f score at a later step since the g score would be higher and since A* is a greedy algorithm, choosing to explore the best board at each step.
 *I am not sure if it is enough to skip exploring a board if its found in the visitedStates unordered set.
* I decided to use an unordered map to keep track of where a board came from to reconstruct the path once a solution is found.
*
* The aStar algorithm is a greedy algorithm. It chooses the most optimal board at each step of the process. This means that duplicate
* boards with a lower g score will not be found.
*/
void SlidingPuzzleSolver::aStar(std::string start) {
    //I have to clear member variables for each run using the same object
    visitedStates.clear();
    path.clear();
    numStatesExplored = 0;
    //unordered map to store that this new board state came from this previous board state.
    //I traversed this map backwards to build my path.
    std::unordered_map<std::string, std::string> whereBoardCameFrom;
    Node firstNode(start, 0, manhattanDistance(start));
    //priority queue, the syntax for the comparison operator was tricky. Why is it the opposite?
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openSet;
    openSet.push(firstNode);

    while(!openSet.empty()) {
     Node curNode = openSet.top();
     openSet.pop();
     if(visitedStates.count(curNode.board)) {
         continue;
     }
     if(!visitedStates.count(curNode.board)) {
         visitedStates.insert(curNode.board);
         numStatesExplored++;
     }
        /*
         * To reconstruct the path I am using my unordered map which stores which board a board came from, which means
         * I am getting the path in reverse. To get the correct path I decided to reverse the order of the elements.
         */
     if(curNode.board == goalBoard) {
         std::cout << "Solution was found\n";
         std::string currentboard = goalBoard;
         while(currentboard != startingBoard) {
             path.push_back(currentboard);
             currentboard = whereBoardCameFrom[currentboard];
         }
         path.push_back(startingBoard);
         std::reverse(path.begin(), path.end());
         return;
     }

     int emptyTileIndex = curNode.board.find('_');
     std::vector<int> neighbors = getValidNeighbors(emptyTileIndex);
     //Idk if I should only push the neighbor with the lowest f score or all neighbors. Theoretically the priority queue/min heap would place the best neighbors at the top.
     for(auto neighbor : neighbors) {
         std::string potentialBoard = curNode.board;
         std::swap(potentialBoard[emptyTileIndex], potentialBoard[neighbor]);
         int updatedGValue = curNode.g + 1;
         int updatedFValue = updatedGValue + linearConflict(potentialBoard);
         //maybe check f(n) in this conditional? Do I need to verify g score here? G increments by 1
         //at each step
         //If the potential board was found previously, it would have had a lower g score so I can skip exploring its neighbors here
         if(visitedStates.count(potentialBoard)) {
             continue;
         }
         //If a valid node is pushed this is where I add to the whereBoardCameFrom unordered map
         Node potentialNode(potentialBoard, updatedGValue, updatedFValue);
         if(!visitedStates.count(potentialBoard)) {
             openSet.push(potentialNode);
             whereBoardCameFrom[potentialBoard] = curNode.board;
         }
     }
    }
}

/*every time a swap is made, exclude the previous swap if its the same. I Updated to use the <random> library with the mt19937 generator instead of srand
 *https://en.cppreference.com/w/cpp/numeric/random.html
 *https://en.cppreference.com/w/cpp/numeric/random/uniform_int_distribution.html
*/
void SlidingPuzzleSolver::generateBoard(int numberOfSwaps) {
    std::random_device generator;
    std::mt19937_64 e2(generator());

    int lastEmptyTileIndex = -10000;
    for(int i = 0; i < numberOfSwaps; i++) {
        int emptyTileIndex = startingBoard.find('_');
        std::vector<int> neighbors = getValidNeighbors(emptyTileIndex);
        std::vector<int> neighborsWithoutLastEmptyTileIndex;
         for(int i : neighbors) {
             if(i != lastEmptyTileIndex) {
                 neighborsWithoutLastEmptyTileIndex.push_back(i);
             }
         }
          std::uniform_int_distribution<int> distribution(0, neighborsWithoutLastEmptyTileIndex.size() - 1);
         int randomIndex = distribution(e2) % neighborsWithoutLastEmptyTileIndex.size();
         std::swap(startingBoard[emptyTileIndex], startingBoard[neighborsWithoutLastEmptyTileIndex[randomIndex]]);
         lastEmptyTileIndex = emptyTileIndex;
         neighbors.clear();
         neighborsWithoutLastEmptyTileIndex.clear();
    }
}

const std::string & SlidingPuzzleSolver::getBoard() const {
    return startingBoard;
}

const std::vector<std::string> & SlidingPuzzleSolver::getPath() const {
    return path;
}

int SlidingPuzzleSolver::getNumberOfStepsExplored() const {
    return numStatesExplored;
}


