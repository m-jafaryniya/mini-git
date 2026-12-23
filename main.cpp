#include <iostream>
#include "structures/Queue.h"
#include "structures/Stack.h"

int main() {
 Stack<int> s;
 s.push(1); s.push(2); s.push(3);
 for (Stack<int>::Iterator it = s.iterator(); it.hasNext();)
  std::cout << it.next() << " ";
    std::cout << "\n" << s.pop() << "\n";
}