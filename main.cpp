#include <iostream>
#include "structures/Queue.h"
int main() {
    Queue<int> q;
    q.enqueue(10); q.enqueue(20); q.enqueue(30);

    for (Queue<int>::Iterator it = q.begin(); it.hasNext();)
        std::cout << it.next() << " ";          // 10 20 30
    std::cout << "\nsize = " << q.size() << "\n"; // هنوز 3

    std::cout << q.dequeue() << "\n";            // 10
    q.removeLast();
    std::cout << q.size() << "\n";               // 1
}