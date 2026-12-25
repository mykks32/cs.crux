/**
 * Problem   : Queue using Linked List
 * Topic     : Queue
 * ---------------------------------------------
 * Approach        : Singly linked list with two pointers.
 *                   front_ -> first node (dequeue removes it)
 *                   rear_  -> last node  (enqueue links after it)
 *                   size_ counts nodes so isFull() can use a chosen MAX.
 * Time Complexity : O(1) for enqueue, dequeue, peek, isEmpty, isFull
 *                   O(n) for display
 * Space Complexity: O(n), one node per item
 *
 * Why linked list:
 *   No wasted cells like the linear queue, and no % wrap-around like the
 *   circular queue: nodes are created on enqueue and deleted on dequeue.
 *
 *   enqueue 10,20,30 -> front_ -> [10] -> [20] -> [30] <- rear_
 *   dequeue          -> front_ -> [20] -> [30] <- rear_   (10 deleted)
 */
#include <cstddef>
#include <iostream>
using namespace std;

// Size of LinkedList Queue
const int MAX = 5;

// Class
struct Node {
  // Data part of the node
  int data_;

  // Pointer to the next node
  Node* next_;

  /* Constructor
     Stores the value and sets next_ to nullptr (no node after it yet)
     Example: Node n(10); -> data_ = 10, next_ = nullptr
  */
  Node(int val) : data_(val), next_(nullptr) {}
};

// Class
class Queue {
 private:
  // nullptr means "no items yet"
  Node* front_;  // first node (removed by dequeue)
  Node* rear_;   // last node  (new nodes are linked after it)
  int size_;     // number of nodes (used by isFull)

 public:
  /* Constructor
     Example: Queue q; -> front_ = nullptr, rear_ = nullptr, size_ = 0
  */
  Queue() : front_(nullptr), rear_(nullptr), size_(0) {}

  /* Destructor
     Frees every node left in the queue when q goes out of scope
     Example: [10]->[20] at exit -> both nodes deleted (no memory leak)
  */
  ~Queue() {
    while (front_ != nullptr) {
      Node* temp = front_;
      front_ = front_->next_;
      delete temp;
    }
  }

  /* Empty when there is no front node
     Example: front_ = nullptr -> true
  */
  bool isEmpty() { return front_ == nullptr; }

  /* Full when the number of nodes reaches MAX (a limit we choose).
     A linked list has no real size limit; MAX just lets us show overflow.
     Example: size_ = 5, MAX = 5 -> true
  */
  bool isFull() { return size_ == MAX; }

  /* Add item at the back: link a new node after rear_, then move rear_ to it
     Example: [10]->[20]  enqueue(30) -> [10]->[20]->[30], rear_ = 30
     First item: front_ = rear_ = new node
  */
  void enqueue(int x) {
    if (isFull()) {
      cout << "Queue Overflow" << endl;
      return;
    }

    Node* temp = new Node(x);  // data_ = x, next_ = nullptr

    if (isEmpty()) {
      // first item: it is both front and rear
      front_ = rear_ = temp;
    } else {
      // link after current last node
      rear_->next_ = temp;

      // new node is now the last
      rear_ = temp;
    }

    size_++;
    cout << "Enqueued: " << x << endl;
  }

  /* Remove item from the front: move front_ to the next node, delete the old one
     Example: [10]->[20]->[30]  dequeue() -> prints 10, [20]->[30]
     Last item removed: front_ = rear_ = nullptr
  */
  void dequeue() {
    if (isEmpty()) {
      cout << "Queue Underflow" << endl;
      return;
    }

    Node* temp = front_;  // remember the node to delete
    cout << "Dequeued: " << temp->data_ << endl;

    // move front_ to the next node
    front_ = front_->next_;

    // removed the last item -> rear_ must not point at a deleted node
    if (front_ == nullptr) rear_ = nullptr;

    delete temp;  // free the removed node
    size_--;
  }

  /* Look at the front item without removing it
     Example: [10]->[20]->[30] -> "Front: 10"
  */
  void peek() {
    if (isEmpty()) {
      cout << "Queue is empty" << endl;
      return;
    }
    cout << "Front: " << front_->data_ << endl;
  }

  /* Print items by walking from front_ to rear_ using next_
     Example: [10]->[20]->[30] -> "Queue: 10 20 30 (front=10, rear=30)"
  */
  void display() {
    if (isEmpty()) {
      cout << "Queue is empty" << endl;
      return;
    }
    cout << "Queue: ";
    Node* temp = front_;  // start at the first node
    while (temp != nullptr) {
      cout << temp->data_ << " ";
      temp = temp->next_;  // move to the next node
    }
    cout << "(front=" << front_->data_ << ", rear=" << rear_->data_ << ")"
         << endl;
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
