/**
 * Problem   : Linear Queue using Array
 * Topic     : Queue
 * ---------------------------------------------
 * Approach        : Fixed array of size MAX with two indices.
 *                   front_ -> index of the first item
 *                   rear_  -> index of the last item
 *                   Enqueue moves rear_ right, dequeue moves front_ right.
 * Time Complexity : O(1) for enqueue, dequeue, front, isEmpty, isFull
 *                   O(n) for display
 * Space Complexity: O(MAX)
 *
 * Why space is wasted:
 *   front_ and rear_ only move right. Once rear_ reaches MAX - 1 the queue
 *   reports "full", even if dequeues have freed cells before front_.
 *
 *   Enqueue 10,20,30,40,50 -> [10][20][30][40][50]  front_=0, rear_=4
 *   Dequeue twice          -> [ _][ _][30][40][50]  front_=2, rear_=4
 *   Enqueue 60             -> Overflow, but cells 0 and 1 are free.
 *
 *   Those freed cells can't be reused until the queue is fully empty.
 *   This is the main limitation of a linear queue. A circular queue
 *   overcomes it by letting rear_ wrap around to index 0
 *   (see 02-circular-queue-array).
 */
#include <iostream>
using namespace std;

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

  /* Full when rear_ reaches the last cell (even if cells before front_ are free)
     Example: rear_ = 4, MAX = 5 -> true
  */
  bool isFull() { return rear_ == MAX - 1; }

  /* Add item at the back
     Example: [10][20][ _][ _][ _] rear_=1 -> rear_=2, arr_[2]=30
  */
  void enqueue(int x) {
    if (isFull()) {
      cout << "Queue Overflow" << endl;
      return;
    }
    if (isEmpty()) front_ = 0;  // first item
    arr_[++rear_] = x;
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
      front_++;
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
    for (int i = front_; i <= rear_; i++) cout << arr_[i] << " ";
    cout << " (front=" << front_ << ", rear=" << rear_ << ")" << endl;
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
        q.enqueue(val);
        break;
      case 2:
        q.dequeue();
        break;
      case 3:
        q.peek();
        break;
      case 4:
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
