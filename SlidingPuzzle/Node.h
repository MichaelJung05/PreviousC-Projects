//
// Created by lolmi on 5/20/2025.
//

#ifndef NODE_H
#define NODE_H
#include <string>

//Given a board state, a node is the possible board state when a move is made.
//The node is basically a board with a possible move made. Each node contains its board, g score, and f score.
struct Node{
  //the string representation of the Node which is a board
  std::string board;
  //The board has a cost from the start
  int g;
  //might be costly since an NxN loop is done when reheapifying
  int f;
  Node(const std::string& board,int g, int f) : board(board), g(g), f(f){}

  bool operator>(const Node& otherNode) const {
    return f > otherNode.f;
  }
  bool operator<(const Node& otherNode) const {
    return f < otherNode.f;
  }
};
#endif //NODE_H
