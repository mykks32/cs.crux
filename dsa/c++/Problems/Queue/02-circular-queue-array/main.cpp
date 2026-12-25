/**
 * Problem   : Circular Queue using Array
 * Topic     : Queue
 * ---------------------------------------------
 * Approach        : Fixed array of size MAX with two indices that wrap
 *                   around using % MAX.
 *                   front_ -> index of the first item
 *                   rear_  -> index of the last item
 *                   Full when (rear_ + 1) % MAX == front_.
 * Time Complexity : O(1) for enqueue, dequeue, peek, isEmpty, isFull
 *                   O(n) for display
 * Space Complexity: O(MAX)
 *
 * Why it fixes the linear queue:
 *   Cells freed by dequeue are reused, because rear_ wraps back to 0.
 *
 *   Enqueue 1..5, dequeue twice -> [ _][ _][ 3][ 4][ 5]  front_=2, rear_=4
 *   Enqueue 6, 7                -> [ 6][ 7][ 3][ 4][ 5]  front_=2, rear_=1
 */
#include <iostream>
using namespace std;

// Size of Circular Queue
const int MAX = 5;

// Class
class Queue {
 private:
  int arr_[MAX];

  // -1 means "no items yet"
  int front_;
  int rear_;

 public:
  /* Reference: Member initializer list alternative

     Queue() : front_(-1), rear_(-1) {}
               ▲      ▲
               │      └── 2. Value it starts with
               └───────── 1. Class variable
  */

  /* Constructor
     Example: Queue q; -> front_ = -1, rear_ = -1 (empty queue)
  */
  Queue() {
    this->front_ = -1;
    this->rear_ = -1;
  }

  /* Empty when nothing was added, or everything added was removed
     Example: front_ = -1 -> true
  */
  bool isEmpty() { return front_ == -1; }

  /* Full when the next cell after rear_ is front_ (wraps around)
     Example: front_ = 2, rear_ = 1 -> (1 + 1) % 5 == 2 -> true
  */
  bool isFull() { return (rear_ + 1) % MAX == front_; }

  /* Add item at the back
     Example: [10][20][ _][ _][ _] rear_=1 -> rear_=2, arr_[2]=30
  */
  void enqueue(int x) {
    if (isFull()) {
      cout << "Queue Overflow" << endl;
      return;
    }

    if (isEmpty()) front_ = 0;  // first item

    /* Circular queue (MAX = 5)
        Before: [ _][ _][ _][ 20][ 30] (front_ = 3, rear_ = 4)
        Enqueue(40): rear_ = (4 + 1) % 5 = 0 -> arr_[0] = 40
        After:  [40][ _][ _][ 20][ 30] (front_ = 3, rear_ = 0)
    */
    rear_ = (rear_ + 1) % MAX;
    arr_[rear_] = x;
    cout << "Enqueued: " << x << endl;
  }

  /* Remove item from the front by moving front_ right (no shifting)
     Example: [10][20][30] front_=0 -> prints 10, front_=1
  */
  void dequeue() {
    if (isEmpty()) {
      cout << "Queue Underflow" << endl;
      return;
    }

    cout << "Dequeued: " << arr_[front_] << endl;

    if (front_ == rear_) {
      // Removed the last item -> reset so the array can be reused
      front_ = rear_ = -1;
    } else {
      front_ = (front_ + 1) % MAX;
    }
  }

  /* Look at the front item without removing it
     Example: [ _][20][30] front_=1 -> prints 20
  */
  void peek() {
    if (isEmpty()) {
      cout << "Queue is empty" << endl;
      return;
    }
    cout << "Front: " << arr_[front_] << endl;
  }

  /* Print items from front_ to rear_, plus the indices
     Example: [ _][20][30] -> "Queue: 20 30  (front=1, rear=2)"
  */
  void display() {
    if (isEmpty()) {
      cout << "Queue is empty" << endl;
      return;
    }

    cout << "Queue: ";
    int i = front_;
    while (true) {
      cout << arr_[i] << " ";
      if (i == rear_) break;
      i = (i + 1) % MAX;
    }
    cout << "(front=" << front_ << ", rear=" << rear_ << ")" << endl;
  }
};

int main() {
  // Driver / menu
  Queue q;
  int choice = 0, val;

  /* Menu loop (exam style: do-while until Exit)
     Example: 1 -> 10, 1 -> 20, 2 -> "Dequeued: 10", 4 -> "Queue: 20"
  */
  do {
    cout << "\n1. Enqueue\n2. Dequeue\n3. Peek/Front\n4. Display\n5. Exit\n"
         << "Choice: ";

    // Stop on non-number input instead of looping forever
    if (!(cin >> choice)) break;

    switch (choice) {
      case 1:
        cout << "Enter value: ";
        if (!(cin >> val)) return 0;
        // enqueue
        q.enqueue(val);
        break;
      case 2:
        // dequeue
        q.dequeue();
        break;
      case 3:
        // peek
        q.peek();
        break;
      case 4:
        // display
        q.display();
        break;
      case 5:
        break;
      default:
        cout << "Invalid choice" << endl;
    }

  } while (choice != 5);

  return 0;
}
