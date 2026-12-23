
#ifndef MINI_GIT_QUEUE_H
#define MINI_GIT_QUEUE_H

#include <stdexcept>
#include "QueueNode.h"
#include "QueueIterator.h"

template <typename T>
class Queue {
  public:
    using Iterator = QueueIterator<T>;
    Queue() : head_(nullptr), tail_(nullptr), count_(0) {}

    Queue(const Queue& o) : head_(nullptr), tail_(nullptr), count_(0) {
      for (Node* p = o.head_; p != nullptr; p = p->next_) enqueue(p->data);
    }

    Queue& operator=(const Queue& o) {
      if (this != &o) {
        clear();
        for (Node* p = o.head_; p != nullptr; p = p->next_) enqueue(p->data);
      }
      return *this;
    }

    ~Queue() { Clear(); }

    void enqueue(const T& value) {
      Node* p = new Node(value);
      if (tail_ == nullptr) {
        head_ = tail_ = p;
      } else {
        tail_->next = p;
        tail_ = p;
      }
      count_++;
    }

    T dequeue() {
      if (head_ == nullptr) {
        throw std::runtime_error("Queue : dequeue from empty queue");
      }
      Node* old =  head_;
      T value = old -> data;
      head_ = head_->next;
      if (head_ == nullptr) {
        tail_ = nullptr;
      }
      delete old;
      count_--;
      return value;
    }

    T removeLast() {
      if (head_ == nullptr) {
        throw std::runtime_error("Queue : removeLast from empty queue");
      }
      T value = tail_ -> data;
      if (head_ == tail_) {
        delete head_;
        head_ = tail_ = nullptr;
      } else {
        Node* p = head_;
        while (p->next != tail_) p = p->next;
        delete tail_;
        tail_ = p;
        tail_->next = nullptr;
      }
      count_--;
      return value;
    }

    const T& front() const {
      if (head_ == nullptr) {
        throw std::runtime_error("Queue : front from empty queue");
      }
      return head_ -> data;
    }

    void clear() {
      while (head_ != nullptr) {
        Node* p = head_;
        head_ = head_->next;
        delete p;
      }
      tail_ = nullptr;
      count_ = 0;
    }

    bool isEmpty() const {
      return count_ == 0;
    }

    int size() const {
      return count_;
    }

    Iterator begin() const {
      return Iterator(head_);
    }

    Iterator end() const {
      return Iterator(nullptr);
    }




  private:
    using Node = QueueNode<T>;
    Node* head_;
    Node* tail_;
    int count_;
};

#endif //MINI_GIT_QUEUE_H