/**
 * Problem   : Linear Queue using Array
 * Topic     : Queue
 * ---------------------------------------------
 * Approach        :
 * Time Complexity :
 * Space Complexity:
 */
#include <iostream>
using namespace std;

// TODO: write your class / functions here
class Queue {
 private:
  int front = 0;
  int size = 0;
  int capacity = 4;

 public:
  /* Reference: Member initializer list alternative

     Queue(int capacity) : capacity(capacity) {}
                           ▲        ▲
                           │        └── 2. Input value passed in (e.g., 10)
                           └─────────── 1. Class variable
  */
  Queue(int capacity) { this->capacity = capacity; }
};

int main() {
  // TODO: menu / test cases

  return 0;
}
