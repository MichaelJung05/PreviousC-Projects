//
// Created by lolmi on 4/8/2025.
//

#ifndef AVLTREE_H
#define AVLTREE_H
#include "TreeNode.h"
#include <initializer_list>
#include <iostream>
#include <queue>
#include <functional>
#include <algorithm>

template <typename T>
class AVLTree {
TreeNode<T> *root;
TreeNode<T>* copy(const TreeNode<T>* node);
void push(TreeNode<T>*& node,const T& data);
//private functions
  void inorder(void (*f)(T& data), TreeNode<T>* node);
  void preorder(void (*f)(T& data), TreeNode<T>* node);
  void postorder(void (*f)(T& data), TreeNode<T>* node);
  void clear(TreeNode<T>* root);

  //balance after removing a node
  void remove(TreeNode<T>*& node, const T& target);

  //new functions for AVL tree
  TreeNode<T>* rightRotation(TreeNode<T>* leftHeavy);
  TreeNode<T>* leftRotation(TreeNode<T>* rightHeavy);
  int subTreeHeight(TreeNode<T>* node);
  int balanceFactor(TreeNode<T>* node);
  void adjustTreeHeight(TreeNode<T>* node);
  TreeNode<T>* balanceTree(TreeNode<T>* tree);
public:
  //constructors and big 3
  AVLTree(std::initializer_list<T>& list);
  AVLTree();
  AVLTree(const AVLTree& tree);
  ~AVLTree();
  AVLTree& operator=(const AVLTree& tree);

  //balance after each push
  void push(const T& data);
  //remove right most node
  // void pop(const T& target);

  //syntax for function parameters
  void inorder(void (*f)(T& data) = [](T& data){std::cout << data;});
  void preorder(void (*f)(T& data) = [](T& data){std::cout << data;});
  void postorder(void (*f)(T& data) = [](T& data){std::cout << data;});
  void breadthorder(void (*f)(T& data) = [](T& data){ std::cout << data << " "; });

  //function parameters for functions from different classes
  template <typename U>
  void inorder(void (U::*f)(T& data), U& obj);
  template <typename U>
  void preorder(void (U::*f)(T& data), U& obj);
  template <typename U>
  void postorder(void (U::*f)(T& data), U& obj);
  //I changed the function slightly so I can use it in the clear function as a lambda function
  void postorder(TreeNode<T>* node, std::function<void(TreeNode<T>*)> f);
  template <typename U>
  void breadthorder(void (U::*f)(T& data), U& obj);

  template <typename S>
  void inorder(S func, TreeNode<T>* node);
  template <typename S>
  void preorder(S func, TreeNode<T>* node);
  template <typename S>
  void postorder(S func, TreeNode<T>* node);

  void clear();

  //new functions for AVL tree
  bool isLeaf(TreeNode<T>* node);
  bool oneChild(TreeNode<T>* node);
  TreeNode<T>* findNextSuccessor(TreeNode<T>* node);

  //public version
  void remove(const T& data);
};
#include "AVLTree.cpp"
#endif //AVLTREE_H
