
#ifndef MINI_GIT_DYNARRAY_H
#define MINI_GIT_DYNARRAY_H

#include <stdexcept>

template <typename T>
class DynArray {
    public:
    DynArray() : data_(nullptr), size_(0), cap_(0){}

    DynArray(const DynArray& o) : data_(nullptr), size_(0), cap_(0) {
        for (int i = 0; i < o.size_; i++) {
            push_back(o.data_[i]);
        }
    }

    DynArray& operator=(const DynArray& o) {
        if (this != &o) {
            clear();
            for (int i = 0; i < o.size_; i++) {
                push_back(o.data_[i]);
            }
        }
        return *this;
    }

    ~DynArray() {delete[] data_;}

    void push_back(const T& v) {
        if (size_ == cap_) {
            grow();
        }
        data_[size_++] = v;
    }

    T pop_back() {
        if (size_ == 0) {
            throw std::out_of_range("DynArray::pop_back: empty array");
        }
        return data_[--size_];
    }

    void removeAt(int i) {
        if (i < 0 || i >= size_) {
            throw std::out_of_range("DynArray::removeAt: index out of range");
        }
        for (int j = i; j < size_ - 1; j++) {
            data_[j] = data_[j + 1];
        }
        size_--;
    }

    T& operator[](int i) {
        if (i < 0 || i >= size_) {
            throw std::out_of_range("DynArray::operator[]: index out of range");
        }
        return data_[i];
    }

    const T& operator[](int i) const {
        if (i < 0 || i >= size_) {
            throw std::out_of_range("DynArray::operator[]: index out of range");
        }
        return data_[i];
    }

    int size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

    void clear() {
        size_ = 0;
    }

    private:
    T* data_;
    int size_;
    int cap_;

    void grow() {
        int newCap = (cap_ == 0 ) ? 4 : cap_ * 2;
        T* nd = new T[newCap];
        for (int i = 0; i < size_; i++) {
            nd[i] = data_[i];
        }
        delete[] data_;
        data_ = nd;
        cap_ = newCap;
    }

};

#endif //MINI_GIT_DYNARRAY_H