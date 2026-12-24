#include "Node.h"

Node::Node(const std::pair<int, int>& coordinates, const int& value) : coordinates(coordinates), value(value), validCombinations({}), validNeighbors({}) {}

void Node::generateValidCombinations(std::vector<std::pair<int, int>>& current, const int& index)
{
    if(current.size() == value)
    {
        validCombinations.push_back(current);
        return;
    }
    for(int i = index; i < validNeighbors.size(); i++)
    {
        current.emplace_back(validNeighbors[i]);
        generateValidCombinations(current, i + 1);
        current.pop_back();
    }
}

void Node::generateValidNeighbors(const std::vector<std::vector<char>>& board)
{
    for(int i = coordinates.first - 1; i <= coordinates.first + 1; i++)
        for(int j = coordinates.second - 1; j <= coordinates.second + 1; j++)
            if(i >= 0 && j >= 0 && i < board.size() && j < board[0].size() && (board[i][j] == '0' || board[i][j] == 'X'))
                validNeighbors.emplace_back(i, j);
}

const std::vector<std::vector<std::pair<int, int>>>& Node::getValidCombinations()
{
    return validCombinations;
}

const std::pair<int, int>& Node::getCoordinates() const
{
    return coordinates;
}

Node::iterator Node::begin()
{
    return validCombinations.begin();
}

Node::iterator Node::end()
{
    return validCombinations.end();
}

Node& Node::operator++()
{
    ++value;
    return *this;
}

Node Node::operator++(int)
{
    Node temp = *this;
    ++*this;
    return temp;
}

Node& Node::operator--()
{
    --value;
    return *this;
}

Node Node::operator--(int)
{
    Node temp = *this;
    --*this;
    return temp;
}

int Node::getValue() const
{
    return value;
}

void Node::increment()
{
    ++value;
}

void Node::decrement()
{
    --value;
}