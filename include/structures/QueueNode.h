
#ifndef MINI_GIT_QUEUENODE_H
#define MINI_GIT_QUEUENODE_H

template <typename T>
struct QueueNode {
    T data;
    QueueNode* next;
    explicit  QueueNode(const T& d) : data(d), next(nullptr) {}
};

#endif //MINI_GIT_QUEUENODE_H