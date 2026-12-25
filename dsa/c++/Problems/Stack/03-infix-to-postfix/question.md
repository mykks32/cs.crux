# Infix to Postfix Conversion

**Topic:** Stack

## Question
Convert an infix expression (operands A-Z/0-9, operators + - * / ^, brackets) to postfix using a stack. ^ is right-associative.

## Example
```
A+B*(C-D)/E -> ABCD-*E/+
```

## Exam tips
- Write it **menu driven** (`do { ... } while (choice != exit)`) when the question asks for operations.
- Handle the edge cases: empty, full, overflow and underflow, a single element.
- Be ready to state the time and space complexity.
