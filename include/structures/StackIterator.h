
#ifndef MINI_GIT_STACKITERATOR_H
#define MINI_GIT_STACKITERATOR_H

#include "StackNode.h"

template <typename T>
class StackIterator {
    public:
    explicit StackIterator(StackNode<T>* n = nullptr) : current(n) {}
    bool hasNext() const {
        return current != nullptr;
    }
    T& next() {
        T& r = current->data;
        current = current->next;
        return r;
    }

    private:
    StackNode<T>* current;
};

#endif //MINI_GIT_STACKITERATOR_H