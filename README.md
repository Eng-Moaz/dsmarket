# dsmarket

Supermarket Management System - Data Structures project.

## Data structures

| File | Data structure | Used for |
|------|----------------|----------|
| `src/NodeType.h` | Node (`info`, `link`) | Shared by the linked list and the hash table |
| `src/HashTable.h` | Hash Table (chaining) | Adding, searching, updating and deleting products by code |
| `src/Queue.h` | Circular Array Queue | Customer service line and restock orders |
| `src/PriorityQueue.h` | Max-Heap | Express / VIP checkout |
| `src/Stack.h` | Array Stack | Undo in the shopping cart |
| `src/LinkedList.h` | Linked List | Shopping cart |
| `src/BST.h` | Binary Search Tree | Showing all products sorted by code |

`src/main.cpp` has the menus and uses all of them.

## Build and run

```
g++ -std=c++17 src/*.cpp -o dsmarket
./dsmarket
```
