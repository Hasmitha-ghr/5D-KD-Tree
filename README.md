# 5D KD-Tree for Spatial Search

A C++ implementation of a 5-Dimensional KD-Tree developed as part of a Data Structures and Algorithms course project.

The project explores how KD-Trees can be used to efficiently search multidimensional data by reducing unnecessary comparisons. It supports nearest-neighbour search, radius-based search, orthogonal range search, and point insertion.

## Features

- Balanced KD-Tree construction 
- Five-dimensional point representation
- Dynamic point insertion
- Nearest-neighbour search
- Radius-based search
- Orthogonal range search
- Branch-and-bound pruning
- Brute-force verification of search results

## Distance Metrics

The project supports three distance metrics:

- **Euclidean Distance:** Straight-line distance between two points.
- **Manhattan Distance:** Sum of absolute differences across all dimensions.
- **Max Norm Distance:** Maximum absolute difference across all dimensions.

## How It Works

### 1. KD-Tree Construction

The program generates 200 random 5-dimensional points with coordinates ranging from -10 to 10.

At each recursive level, the tree selects a splitting dimension using:

    axis = depth % DIM

The median point is selected using `nth_element()` to construct a balanced tree without fully sorting the points at every level.

### 2. Nearest-Neighbour Search

The algorithm finds the closest point to the given query point using Euclidean distance.

It first searches the nearer subtree and visits the opposite subtree only if it could contain a closer point.

### 3. Radius-Based Search

Finds all points within a given radius of the query point.

The search supports Euclidean, Manhattan, and Max Norm distances.

### 4. Orthogonal Range Search

Finds all points that lie within the specified lower and upper bounds in all five dimensions.

Subtrees that cannot contain points within the given range are skipped.

### 5. Point Insertion

A new 5D point can be inserted into the existing tree by comparing its coordinate along the current splitting dimension.

The tree is not automatically rebalanced after insertion.

## Complexity Analysis

| Operation | Time Complexity |
|---|---|
| Tree Construction | O(n log n) average |
| Point Insertion | O(log n) when balanced |
| Nearest-Neighbour Search | O(log n) average under suitable assumptions |
| Nearest-Neighbour Search (Worst Case) | O(n) |
| Range Search (Worst Case) | O(n) |
| Brute-Force Search | O(n) |

**Space Complexity:** O(n)

## Verification

The KD-Tree search results are compared with brute-force results to verify correctness.

The program verifies:

- Radius search for all three distance metrics
- Nearest-neighbour search
- Orthogonal range search
- Nearest-neighbour search after insertion

The program prints `PASS` when the results match and `FAIL` otherwise.

## How to Run

### Requirements

- C++ compiler (GCC or G++)
- C++11 or later

### Compile

```bash
g++ -std=c++11 main.cpp -o kdtree
```

### Run

```bash
./kdtree
```

On Windows:

```bash
kdtree.exe
```

## Sample Input

Query point:

```text
1 2 3 4 5
```

Radius:

```text
5
```

Lower bounds:

```text
-5 -5 -5 -5 -5
```

Upper bounds:

```text
5 5 5 5 5
```

New point for insertion:

```text
1 2 3 4 5
```

## Project Structure

```text
5D-KD-Tree/
├── main.cpp
└── README.md
```

## Technologies Used

- C++
- Standard Template Library (STL)
- Recursion
- Dynamic Memory Allocation
- Spatial Searching
- Branch-and-Bound Pruning

## Learning Outcomes

Through this project, I gained a better understanding of:

- Multidimensional data structures
- Recursive tree construction
- Spatial search algorithms
- Branch-and-bound techniques
- Time and space complexity analysis
- Comparing optimized algorithms with brute-force approaches

## Future Improvements

- Automatic tree rebalancing after insertion
- K-nearest-neighbour search
- Runtime benchmarking
- Support for larger datasets
- Configurable number of dimensions

## Course Information

**Course:** Data Structures and Algorithms

**Project Type:** Course Project
