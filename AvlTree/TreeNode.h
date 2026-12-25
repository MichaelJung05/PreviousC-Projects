//
// Created by lolmi on 4/2/2025.
//

#ifndef TREENODE_H
#define TREENODE_H
template <typename T>
struct TreeNode{
    T data;
    TreeNode<T> *left = nullptr, *right = nullptr;
    int height = 1;
public:
    TreeNode(const T& data) : data(data), left(nullptr), right(nullptr), height(1){};
    TreeNode(const T& data, TreeNode<T>* left, TreeNode<T>* right) :
    data(data), left(left), right(right), height(1) {}
};
#endif //TREENODE_H
