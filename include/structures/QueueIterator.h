
#ifndef MINI_GIT_QUEUEITERATOR_H
#define MINI_GIT_QUEUEITERATOR_H

#include "QueueNode.h"

template <typename T>
class QueueIterator {
    private:
    QueueNode<T>* current;

    public:
    explicit QueueIterator(QueueNode<T>* n = nullptr) : current(n) {}
    bool hasNext() const {
        return current != nullptr;
    }
    T& next() {
        T& ret = current->data;
        current = current->next;
        return ret;
    }
    T& operator*() const {
        return current->data;
    }
    QueueIterator<T>& operator++() {
        current = current->next;
        return *this;
    }
    bool operator==(const QueueIterator<T>& i) const {
        return current == i.current;
    }
    bool operator!=(const QueueIterator<T>& i) const {
        return current != i.current;
    }
};

#endif //MINI_GIT_QUEUEITERATOR_H