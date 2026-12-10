# dsmarket

Supermarket Management System - Data Structures project.

## Data structures

| File | Data structure | Used for |
|------|----------------|----------|
| `src/HashTable.h` | Hash Table | Finding products by code, adding, updating and removing products |
| `src/Queue.h` | Circular Queue | Customer service line and restock orders |
| `src/PriorityQueue.h` | Max-Heap | Checkout line (VIP, then Express, then Regular) |
| `src/Stack.h` | Stack | Undo while scanning items at the cashier |
| `src/LinkedList.h` | Linked List | Shopping cart |
| `src/BST.h` | Binary Search Tree | Showing products sorted by name and finding a product by name |

`src/main.cpp` has the menus and uses all of them.

## Build and run

```
g++ -std=c++17 src/*.cpp -o dsmarket
./dsmarket
```
