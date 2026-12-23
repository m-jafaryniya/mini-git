
#ifndef MINI_GIT_STACK_H
#define MINI_GIT_STACK_H

#include <stdexcept>
#include "StackNode.h"
#include "StackIterator.h"

template <typename T>
class Stack {
  private:
    using Node = StackNode<T>;
    Node* top_;
    int count_;

    void copyFrom(const Stack& s) {
        Node* tail = nullptr;
        for (Node* p = s.top_; p != nullptr; p = p->next_) {
            Node* n = new Node(p->data, nullptr);
            if (tail == nullptr) {
                top_ = n;
            } else {
                tail->next = n;
                tail = n;
            }
            count_ = s.count_;
        }
    }

  public:
    using Iterator = StackIterator<T>;
    Stack () : top_(nullptr), count_(0) {};

    Stack (const Stack& o) : top_(nullptr), count_(0) { copyFrom(o); }

    Stack& operator= (const Stack& o) {
        if (this != &o) {
            clear();
            copyFrom(o);
        }
        return *this;
    }

    ~Stack () { clear(); }

    void push (const T& value) {
        top_ = new Node(value, top_);
        count_++;
    }

    T pop() {
        if (top_ == nullptr) {
            throw std::runtime_error("Stack : pop from empty stack");
        }
        Node* old =  top_;
        T value = old->data;
        top_ = top_->next;
        delete old;
        count_--;
        return value;
    }

    T& top () {
        if (top_ == nullptr) {
            throw std::runtime_error("Stack : top from empty stack");
        }
        return top_->data;
    }

    void clear () {
        while (top_ != nullptr) {
            Node* t = top_;
            top_ = top_->next;
            delete t;
        }
        count_ = 0;
    }

    bool isEmpty () const {
        return count_ == 0;
    }

    int size () const {
        return count_;
    }

    Iterator iterator () const {
        return Iterator(top_);
    }

};

#endif //MINI_GIT_STACK_H