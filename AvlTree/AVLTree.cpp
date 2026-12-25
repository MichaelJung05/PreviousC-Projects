//
// Created by lolmi on 4/8/2025.
//
#include "AVLTree.h"
#ifndef AVLTree_CPP
#define AVLTree_CPP

//private functions
template <typename T>
TreeNode<T>* AVLTree<T>::copy(const TreeNode<T>* node){
    //Will use preorder traversal function in final version for AVL trees
    TreeNode<T>* leftptr;
    TreeNode<T>* rightptr;
    if(!node) {
        return nullptr;
    }
    else {
        leftptr = copy(node->left);
        rightptr = copy(node->right);
        return new TreeNode<T>(node->data, leftptr, rightptr);
    }
}

//private traversal functions with functors
template <typename T>
void AVLTree<T>::inorder(void (*f)(T& data), TreeNode<T>* node){
    if(!node){
        return;
    }
    inorder(f, node->left);
    f(node->data);
    inorder(f, node->right);
}

template <typename T>
void AVLTree<T>::preorder(void (*f)(T& data), TreeNode<T>* node){
    if(!node){
        return;
    }
    f(node->data);
    preorder(f, node->left);
    preorder(f, node->right);
}

template <typename T>
void AVLTree<T>::postorder(void (*f)(T& data), TreeNode<T>* node){
    if(!node){
        return;
    }
    postorder(f, node->left);
    postorder(f, node->right);
    f(node->data);
}
template <typename T>
void AVLTree<T>::postorder(TreeNode<T>* node, std::function<void(TreeNode<T>*)> f) {
    if(!node){
        return;
    }
    else{
        postorder(node->left, f);
        postorder(node->right, f);
        f(node);
    }
}

//public versions
template <typename T>
void AVLTree<T>::inorder(void (*f)(T& data)) {
    inorder(f, root);
}
template <typename T>
void AVLTree<T>::preorder(void (*f)(T& data)) {
    preorder(f, root);
}
template <typename T>
void AVLTree<T>::postorder(void (*f)(T& data)) {
    postorder(f, root);
}
template <typename T>
void AVLTree<T>::breadthorder(void (*f)(T& data)) {
    if (!root) {
        return;
    }
    std::queue<TreeNode<T>*> queue;
    queue.push(root);
    while (!queue.empty()) {
        TreeNode<T>* current = queue.front();
        f(current->data);
        if (current->left) {
            queue.push(current->left);
        }
        if (current->right) {
            queue.push(current->right);
        }
        queue.pop();
    }
}

//function parameters
template <typename T>
template <typename U>
void AVLTree<T>::inorder(void (U::*f)(T& data), U& obj){
    auto func = [&obj, f](T& data) {
        (obj.*f)(data);
    };
    inorder(func, root);
}
template <typename T>
template <typename U>
void AVLTree<T>::preorder(void (U::*f)(T& data), U& obj) {
    auto func = [&obj, f](T& data) {
        (obj.*f)(data);
    };
    preorder(func, root);
}
template <typename T>
template <typename U>
void AVLTree<T>::postorder(void (U::*f)(T& data), U& obj) {
    auto func = [&obj, f](T& data) {
        (obj.*f)(data);
    };
    postorder(func, root);
}
template <typename T>
template <typename U>
void AVLTree<T>::breadthorder(void (U::*f)(T& data), U& obj) {
    if (!root) return;
    std::queue<TreeNode<T>*> queue;
    queue.push(root);
    while (!queue.empty()) {
        TreeNode<T>* current = queue.front();
        (obj.*f)(current->data);
        if (current->left) {
            queue.push(current->left);
        }
        if (current->right) {
            queue.push(current->right);
        }
        queue.pop();
    }
}

//I made this to pass in a functor and a pointer to a node
template <typename T>
template <typename S>
void AVLTree<T>::preorder(S f, TreeNode<T>* node) {
    if (!node) {
        return;
    }
    f(node->data);
    preorder(f, node->left);
    preorder(f, node->right);
}
template <typename T>
template <typename S>
void AVLTree<T>::inorder(S f, TreeNode<T>* node) {
    if (!node) {
        return;
    }
    inorder(f, node->left);
    f(node->data);
    inorder(f, node->right);
}
template <typename T>
template <typename S>
void AVLTree<T>::postorder(S f, TreeNode<T>* node) {
    if (!node) {
        return;
    }
    postorder(f, node->left);
    postorder(f, node->right);
    f(node->data);
}

 //constructors
 template <typename T>
AVLTree<T>::AVLTree(std::initializer_list<T>& list) : root(nullptr){
    for(const T& i : list) {
        push(i);
    }
}

template <typename T>
AVLTree<T>::AVLTree() : root(nullptr){}

//big 3
template <typename T>
AVLTree<T>::AVLTree(const AVLTree& otherTree) : root(nullptr){
    root = copy(otherTree.root);
}

template <typename T>
AVLTree<T>::~AVLTree(){
    //use postorder for delete
    clear();
}

template <typename T>
AVLTree<T>& AVLTree<T>::operator=(const AVLTree& otherTree){
    if(this != &otherTree) {
        clear();
        root = copy(otherTree.root);
    }
    return *this;
}

template <typename T>
void AVLTree<T>::push(TreeNode<T>*& node, const T& data) {
    if(node == nullptr) {
        node = new TreeNode<T>(data);
    }
    else if(data <= node->data){
        push(node->left, data);
    }
    else if(data > node->data){
        push(node->right, data);
    }
    balanceTree(node);
}

template <typename T>
void AVLTree<T>::push(const T& data){
    push(root, data);
}

//problem
template <typename T>
  void AVLTree<T>::clear(TreeNode<T>* rootptr){
    postorder(rootptr, [](TreeNode<T>* node) {
        delete node;
    });
    if(rootptr == root){
        root = nullptr;
    }
}
template <typename T>
void AVLTree<T>::clear(){
    clear(root);
}

template <typename T>
bool AVLTree<T>::isLeaf(TreeNode<T>* node){
    if(node->left == nullptr && node->right == nullptr){
        return true;
    }
    return false;
}

template <typename T>
bool AVLTree<T>::oneChild(TreeNode<T>* node){
    if(node->left == nullptr || node->right == nullptr){
        return true;
    }
    return false;
}
template <typename T>
TreeNode<T>* AVLTree<T>::findNextSuccessor(TreeNode<T>* node){
    TreeNode<T>* walker = node;
    while(walker && walker->left != nullptr){
        walker = walker->left;
    }
    return walker;
}
template <typename T>
void AVLTree<T>::remove(TreeNode<T>*& node, const T& target){
    if(!node){
        return;
    }
    if(target > node->data){
        remove(node->right, target);
    }
    else if(target < node->data){
        remove(node->left, target);
    }
    else{
        if(isLeaf(node)){
            delete node;
            node = nullptr;
        }
        else if(oneChild(node)){
            TreeNode<T>* temp = nullptr;
            if(node->left != nullptr) {
                temp = node->left;
            }
            else if(node->right != nullptr){
                temp = node->right;
            }
            delete node;
            node = temp;
        }
        else{
            TreeNode<T>* successor = findNextSuccessor(node->right);
            node->data = successor->data;
            remove(node->right, successor->data);
        }
    }
    if(node != nullptr) {
        updateHeight(node);
        balanceTree(node);
    }
}
template <typename T>
void AVLTree<T>::remove(const T& data){
    remove(root, data);
}

//IDK what this function is supposed to do so I didn't implement it
// void AVLTree<T>pop(const T& target){}

template <typename T>
int AVLTree<T>::subTreeHeight(TreeNode<T>* node){
    if(!node){
      return 0;
    }
    else{
      return node->height;
    }
}
template <typename T>
int AVLTree<T>::balanceFactor(TreeNode<T>* node){
    if(!node){
      return 0;
    }
    else{
      return subTreeHeight(node->left) - subTreeHeight(node->right);
    }
}
template <typename T>
void AVLTree<T>::adjustTreeHeight(TreeNode<T>* node){
    int heightOfLeftSubTree = subTreeHeight(node->left);
    int heightOfRightSubTree = subTreeHeight(node->right);
    node->height = std::max(heightOfLeftSubTree, heightOfRightSubTree) + 1;
}
template <typename T>
TreeNode<T>* AVLTree<T>::leftRotation(TreeNode<T>* rightHeavy){
    TreeNode<T>* temp = rightHeavy->right;
    rightHeavy->right = temp->left;
    temp->left = rightHeavy;
    adjustTreeHeight(rightHeavy);
    adjustTreeHeight(temp);
    return temp;
}
template <typename T>
TreeNode<T>* AVLTree<T>::rightRotation(TreeNode<T>* leftHeavy){
    TreeNode<T>* temp = leftHeavy->left;
    leftHeavy->left = temp->right;
    temp->right = leftHeavy;
    adjustTreeHeight(leftHeavy);
    adjustTreeHeight(temp);
    return temp;
}
template <typename T>
TreeNode<T>* AVLTree<T>::balanceTree(TreeNode<T>* tree){
    adjustTreeHeight(tree);
    int bf = balanceFactor(tree);

    if(bf > 1){
        if(balanceFactor(tree->left < 0)){
            tree->left = leftRotation(tree->left);
        }
        return rightRotation(tree);
    }
    if(bf < -1){
        if(balanceFactor(tree->right > 0)){
            tree->right = righRotation(tree->right);
        }
        return leftRotation(tree);
    }
    return tree;
}
#endif