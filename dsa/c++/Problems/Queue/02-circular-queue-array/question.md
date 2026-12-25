# Circular Queue using Array

**Topic:** Queue

## Question
Implement a circular queue with rear = (rear+1) % MAX. Detect full and empty correctly.

## Example
```
MAX=3: enq 1,2,3 -> full; deq -> 1; enq 4 -> Display: 2 3 4
```

## Exam tips
- Write it **menu driven** (`do { ... } while (choice != exit)`) when the question asks for operations.
- Handle the edge cases: empty, full, overflow and underflow, a single element.
- Be ready to state the time and space complexity.
