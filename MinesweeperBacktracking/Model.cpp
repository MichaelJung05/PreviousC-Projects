#include "Model.h"

Model::Model() : board(std::vector<std::vector<char>>(14, std::vector<char>(14, '0'))), nodes({}), numberOfBombs(40), width(14), height(14)
{
    generateRandomBoard();
}

void Model::generateRandomBoard()
{
    // Using <random> library to produce a unique board per instantiation.
    std::random_device randomDevice;
    std::mt19937 mersenneTwisterEngine(randomDevice());
    std::uniform_int_distribution distribution(0, 196);

    // Using an unordered set when generating bombs to avoid duplicates.
    std::unordered_set<int> bombs = {};
    while(bombs.size() < numberOfBombs)
        bombs.insert(distribution(mersenneTwisterEngine));

    // Marking the bombs on the board.
    for(const auto& bomb : bombs)
    {
        const int i = bomb / width;
        const int j = bomb % height;
        board[i][j] = 'X';
    }

    // Incrementing the neighboring elements if a bomb is present.
    for(int i = 0; i < height; i++)
        for(int j = 0; j < width; j++)
            if(board[i][j] == 'X')
                incrementNeighboringElements(i, j);

    // Generate nodes for all the elements that are not equal to X or 0.
    generateNodes();
}

void Model::generateNodes()
{
    for(int i = 0; i < height; i++)
        for(int j = 0; j < width; j++)
            if(board[i][j] != 'X' && board[i][j] != '0')
            {
                const int value = board[i][j] - '0';
                Node* newNode = new Node({i, j}, value);
                std::vector<std::pair<int, int>> current = {};
                newNode->generateValidNeighbors(board);
                newNode->generateValidCombinations(current, 0);
                nodes.push_back(newNode);
            }
}

void Model::incrementNeighboringElements(const int& x, const int& y)
{
    for(int i = x - 1; i <= x + 1; i++)
        for(int j = y - 1; j <= y + 1; j++)
            if(i >= 0 && j >= 0 && i < height && j < width && board[i][j] != 'X')
                board[i][j]++;
}

void Model::incrementNeighboringNodes(const std::pair<int, int>& placementCoordinates)
{
    std::vector<Node*> neighboringNodes = getNeighboringNodes(placementCoordinates);
    for(auto& node : neighboringNodes)
        node->increment();
}

void Model::decrementNeighboringNodes(const std::pair<int, int>& placementCoordinates)
{
    std::vector<Node*> neighboringNodes = getNeighboringNodes(placementCoordinates);
    for(auto& node : neighboringNodes)
        node->decrement();
}

std::vector<Node*> Model::getNeighboringNodes(const std::pair<int, int>& placementCoordinates)
{
    std::vector<Node*> neighbors;
    for(auto& node : nodes)
    {
        std::pair<int, int> coordinates = node->getCoordinates();
        if(abs(coordinates.first - placementCoordinates.first) <= 1 && abs(coordinates.second - placementCoordinates.second) <= 1)
            neighbors.push_back(node);
    }
    return neighbors;
}

const std::vector<std::vector<char>>& Model::getBoard() const
{
    return board;
}

void Model::addSolutionStep(const std::pair<int, int>& step)
{
    solutionSteps.push_back(step);
}

void Model::addHoveredBoxStep(const std::pair<int, int>& step)
{
    hoveredBox.push_back(step);
}

void Model::addRemovalStep(const std::pair<int, int>& step)
{
    removalOrder.push(step);
}

const std::vector<std::pair<int, int>>& Model::getSolutionSteps() const
{
    return solutionSteps;
}

const std::vector<std::pair<int, int>>& Model::getHoveredBoxSteps() const
{
    return hoveredBox;
}

std::queue<std::pair<int, int>> Model::getRemovalSteps() const
{
    return removalOrder;
}

Node* Model::getNode(const int& index)
{
    return nodes[index];
}

int Model::getNumberOfNodes() const
{
    return nodes.size();
}

int Model::getWidth() const
{
    return width;
}

int Model::getHeight() const
{
    return height;
}

int Model::getNumberOfBombs() const
{
    return numberOfBombs;
}
