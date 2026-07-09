# KD-Tree Radius Search in 5D

## Overview

This project implements a **5-dimensional KD-Tree** in C++ to perform efficient radius-based searches on multidimensional data. The program generates **200 random points** in a 5D space, builds a KD-Tree, and searches for all points that lie within a specified radius of a given query point.

To verify correctness, the KD-Tree results are compared with a brute-force implementation.

The project supports the following distance metrics:

- Euclidean Distance
- Manhattan Distance
- Chebyshev (Max Norm) Distance

---

## What is a KD-Tree?

A **KD-Tree (K-Dimensional Tree)** is a binary tree used to organize points in a multidimensional space.

Since this project uses **5-dimensional points**, the tree cycles through each dimension while splitting the data:

- Level 0 → Dimension 0
- Level 1 → Dimension 1
- Level 2 → Dimension 2
- Level 3 → Dimension 3
- Level 4 → Dimension 4
- Level 5 → Dimension 0 (repeats)

During a search, the KD-Tree prunes unnecessary branches whenever it is guaranteed that they cannot contain valid points, making the search much faster than checking every point individually.

---

## Features

- Generates 200 random points in a 5-dimensional space
- Builds a KD-Tree recursively
- Performs radius-based searches
- Supports Euclidean, Manhattan, and Chebyshev distance metrics
- Verifies results using a brute-force search
- Implemented using arrays, structs, pointers, and recursion
- Does not use classes or `std::vector`

---

## Implementation Details

The project uses only fundamental C++ concepts:

- 2D arrays to store the dataset
- `struct` for KD-Tree nodes
- Pointers for connecting child nodes
- Recursive algorithms for tree construction and searching
- `qsort()` for sorting points along the current splitting dimension
- `rand()` and `srand()` for generating random points
- Brute-force search for result verification

No STL containers or object-oriented features are used.

---

## Distance Metrics

### Euclidean Distance

```
sqrt((x1-y1)^2 + (x2-y2)^2 + ... + (x5-y5)^2)
```

### Manhattan Distance

```
|x1-y1| + |x2-y2| + ... + |x5-y5|
```

### Chebyshev (Max Norm) Distance

```
max(|x1-y1|, |x2-y2|, ..., |x5-y5|)
```

---

## Project Structure

```
5D-KD-Tree/
│── kdtree.cpp
│── README.md
```

---

## Compilation

Using g++:

```bash
g++ kdtree.cpp -o kdtree
```

---

## Running the Program

```bash
./kdtree
```

The program asks for:

- A 5-dimensional query point
- A search radius

Example input:

```
1.5 -2 3 0.5 -4
7.5
```

---

## Sample Output

```
Euclidean Distance
KD Tree answer count = 2
Brute force count    = 2
Verification: PASS

Manhattan Distance
KD Tree answer count = 0
Brute force count    = 0
Verification: PASS

Max Norm Distance
KD Tree answer count = 28
Brute force count    = 28
Verification: PASS
```

---

## Conclusion

The implementation shows that the same KD-Tree search strategy can be used with **Euclidean**, **Manhattan**, and **Chebyshev** distances by changing only the distance calculation.

For every search, the KD-Tree output is verified against a brute-force implementation to ensure correctness.

---

## Notes

The random number generator is initialized with:

```cpp
srand(42);
```

Using a fixed seed ensures that the same set of random points is generated each time, making the program easier to test and verify.
