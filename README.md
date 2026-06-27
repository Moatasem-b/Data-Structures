# Data Structures Implementation in C++

A comprehensive collection of fundamental data structures implemented from scratch in C++. This repository serves as a personal portfolio and a deep dive into manual memory management, template programming, and object-oriented design patterns.

## Implemented Data Structures & Algorithms

### Linear Data Structures
| Data Structure | Underlying Implementation | Key Concepts Covered |
| :--- | :--- | :--- |
| **Array List** | Dynamic Array | **Amortized** O(1) insertion/scaling, Manual resizing, Rule of Three, Deep copying |
| **Singly Linked List** | Node Chain | Dynamic memory allocation, Pointer manipulation |
| **Doubly Linked List** | Bidirectional Node Chain | Forward/Backward traversal, Last node deletion in O(1) |
| **Stack** | Dynamic Array & Linked List | Last-In-First-Out logic |
| **Queue** | Circular Dynamic Array & Linked List | First-In-First-Out logic, Wrap-around indexing (Modulo arithmetic) |
| **Deque** | Circular Dynamic Array & Linked List | Double-ended insertion/deletion, Ring buffer logic |

### Non-Linear Data Structures
| Data Structure | Underlying Implementation | Key Concepts Covered |
| :--- | :--- | :--- |
| **Binary Search Tree (BST)** | Node-based Binary Tree | Logarithmic search/insert/delete, Tree traversal |
| **Binary Heap** | Array-backed Complete Tree | Priority Queue, Custom **Comparators** (Min/Max Heap support) |
| **Hash Map** | Hash Table (Chaining/Buckets) | **Expected** O(1) search/insert/delete, Collision resolution, Load factor |

### Graphs & Network Algorithms
| Structure / Algorithm | Type Supported | Execution / Traversal Concepts |
| :--- | :--- | :--- |
| **Graph Representation** | Directed & Undirected | Adjacency List / Edge Management |
| **Graph Weights** | Weighted & Unweighted | Cost/Distance modeling |
| **BFS & DFS** | Traversal Algorithms | Level-order (Queue) vs. Deep exploration (Stack/Recursion) |
| **Dijkstra's Algorithm** | Shortest Path | **Greedy** optimization using Priority Queues |

### Searching Algorithms
| Algorithm | Target Structures | Execution / Strategy |
| :--- | :--- | :--- |
| **Binary Search** | Sorted Contiguous Containers (`std::vector`) | Logarithmic O(log n) divide-and-conquer search. Implemented in both iterative and recursive variants. |

---

## Deep Dive: Core Concepts Covered

### 1. Memory Management & RAII
Every data structure managing raw pointers enforces **Resource Acquisition Is Initialization (RAII)**. 
* Implemented custom destructors to clean up dynamic allocations and eliminate memory leaks.
* Followed the **Rule of Three** (Copy Constructors and Copy Assignment Operators) to handle object copying safely and efficiently.

### 2. Exception Safety
Methods that modify data state (like `Stack::operator=`) are designed with the **Strong Exception Guarantee**. If an allocation fails mid-operation, the data structure retains its original state without corruption.

### 3. Generic Programming
All data structures are implemented using C++ **templates**, allowing them to hold any data type (`Stack<int>`, `Stack<std::string>`, etc.).

---

## Getting Started

### Prerequisites
* A C++20 compliant compiler (GCC, or Clang)
* CMake (Optional, for build automation)

### Compilation Example
To run the validation tests manually via terminal:
```bash
g++ -std=c++20 main.cpp -o test
./test
```
