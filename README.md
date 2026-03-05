# 📚 Algorithmic Analysis & Data Structures (Cormen-Series)

### 🚀 Overview
This repository contains a comprehensive suite of 10 laboratory assignments based on the curriculum of **"Introduction to Algorithms" by Cormen, Leiserson, Rivest, and Stein**. Each project focuses on the clean implementation of fundamental algorithms, followed by rigorous **empirical complexity analysis** and performance benchmarking.

### 🛠️ Core Curriculum & Implementations

| Assignment | Focus Area | Key Implementations & Techniques |
| :--- | :--- | :--- |
| **01** | **Direct Sorting** | Bubble, Insertion, and Selection Sort; Best/Avg/Worst case operation counting. |
| **02** | **Heaps & Heapsort** | Bottom-up vs. Top-down Heap build; Iterative vs. Recursive performance profiling. |
| **03** | **Advanced Sorting** | QuickSort, QuickSelect, and Hybridization (switching to Insertion Sort at optimal thresholds). |
| **04** | **Merge K-Lists** | Efficient O(n \log k) merging of $k$ sorted linked lists using a Min-Heap structure. |
| **05** | **Hash Tables** | Open Addressing with Quadratic Probing; Analysis of Search Effort vs. Fill Factor ($\alpha$). |
| **06** | **Tree Transforms** | Linear-time transformations between Parent, Multi-way, and Binary tree representations. |
| **07** | **Order Statistics** | Dynamic OS-Trees using augmented, balanced BSTs for O(\log n) Select and Delete operations. |
| **08** | **Disjoint Sets** | Union by Rank and Path Compression heuristics; Kruskal’s Minimum Spanning Tree (MST). |
| **09** | **Graph BFS** | Breadth-First Search on grids, shortest path reconstruction, and BFS tree visualization. |
| **10** | **Graph DFS** | Depth-First Search, Topological Sorting, and Tarjan’s Strongly Connected Components (SCC). |

### 📊 Performance Evaluation & Methodology
Every assignment includes a technical report (documented in the code headers) based on the following metrics:
* **Manual Operation Counting:** Tracking assignments and comparisons performed on input structures to verify theoretical $O(n) bounds.
* **Empirical Profiling:** Using high-resolution timers to compare execution times across varying input sizes (n=100 to 10,000).
* **Optimization:** Determining optimal "hybrid" thresholds for algorithms like QuickSort to maximize CPU efficiency.



### 💻 Tech Stack
* **Language:** C++
* **Environment:** Visual Studio
* **Tools:** Custom Profiler for automated chart generation and performance metrics.

---
*Implementation based on "Introduction to Algorithms" (CLRS) - 3rd/4th Edition.*