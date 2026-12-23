
#ifndef MINI_GIT_STACKNODE_H
#define MINI_GIT_STACKNODE_H

template <typename T>
struct StackNode {
    T data;
    StackNode *next;
    StackNode (const T& d, StackNode* n) : data(d), next(n) {};
};

#endif //MINI_GIT_STACKNODE_H