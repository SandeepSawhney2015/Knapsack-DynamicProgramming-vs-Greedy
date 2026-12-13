# KnapSackVisualization

A C++ implementation and comparative analysis of greedy algorithms
and dynamic programming for the **0-1 Knapsack Problem**.

This project explores the trade-off between computational efficiency
and solution optimality by comparing three greedy heuristics against
an optimal dynamic programming solution.

## Algorithms

| Algorithm | Strategy | Time Complexity | Guaranteed Optimal |
|---|---|---|---|
| Highest Value | Prioritize highest-value items | O(n log n) | No |
| Lowest Weight | Prioritize smallest items | O(n log n) | No |
| Highest Value-to-Weight Ratio | Prioritize value per unit of weight | O(n log n) | No |
| Dynamic Programming | Evaluate take-or-skip decisions using memoization | O(nC) | Yes |

Where:
- `n` = Number of items
- `C` = Knapsack capacity

## Dynamic Programming

The dynamic programming implementation uses top-down recursion
with 2D memoization.

Each state is represented by the current item index and remaining
knapsack capacity:

```cpp
memo[item][capacity]
```

For every item, the algorithm evaluates two possible decisions:

- **Take:** Add the item's value and reduce the remaining capacity.
- **Skip:** Advance to the next item without modifying the capacity.

The recurrence is:

```cpp
dp(i, C) = max(
    dp(i + 1, C),
    value[i] + dp(i + 1, C - weight[i])
);
```

The take branch is only evaluated if the item fits.

By evaluating both decisions and caching previously computed
subproblems, dynamic programming guarantees an optimal solution.

### Complexity

- Time Complexity: `O(nC)`
- Space Complexity: `O(nC)`

## Greedy Algorithms

Three greedy heuristics are implemented using custom C++ comparators
and `std::sort`.

### Highest Value

Sorts items in descending order of value.

### Lowest Weight

Sorts items in ascending order of weight.

### Highest Value-to-Weight Ratio

Sorts items in descending order of value divided by weight.

All three strategies use a shared greedy execution function that
iterates through the sorted items and takes each item if it fits
within the remaining capacity.

### Complexity

- Sorting: `O(n log n)`
- Traversal: `O(n)`
- Overall Time Complexity: `O(n log n)`
- Auxiliary Space Complexity: Typically `O(log n)`

## Benchmarking

The testing framework includes 12 predefined test cases and
10,000 randomized knapsack problems.

### Randomized Test Parameters

| Parameter | Minimum | Maximum |
|---|---:|---:|
| Number of Items | 5 | 30 |
| Item Value | 1 | 100 |
| Item Weight | 1 | 30 |
| Knapsack Capacity | 10 | 100 |

Each algorithm receives an identical copy of the generated dataset
to ensure a fair comparison.

Randomized tests are generated using `std::mt19937` with a fixed
seed to ensure reproducibility.

### Performance Metrics

The benchmarking framework measures:

- Percentage of tests where each greedy algorithm is optimal.
- Average solution value relative to dynamic programming.
- Worst-case solution value relative to dynamic programming.
- Percentage of tests where at least one greedy strategy is optimal.
- Percentage of tests where DP outperforms all greedy strategies.

### Example Counterexample

Consider a knapsack with a capacity of 10:

| Item | Value | Weight |
|---|---:|---:|
| A | 100 | 9 |
| B | 60 | 5 |
| C | 59 | 5 |
| D | 40 | 2 |

| Algorithm | Solution Value |
|---|---:|
| Highest Value | 100 |
| Lowest Weight | 100 or 99 |
| Highest Value-to-Weight Ratio | 100 |
| Dynamic Programming | 119 |

Dynamic programming selects items B and C, achieving a higher
total value than all three greedy strategies.

The lowest-weight result may vary due to equal-weight ordering.

## Project Structure

```text
KnapSackVisualization/
├── main.cpp
├── Greedy.cpp
├── Greedy.hpp
├── DynamicProgramming.cpp
├── DynamicPrograming.hpp
├── KnapSackItems.hpp
├── Makefile
├── .gitignore
└── README.md
```

| File | Description |
|---|---|
| `main.cpp` | Testing and benchmarking framework |
| `Greedy.cpp` | Greedy algorithm implementations |
| `Greedy.hpp` | Custom comparators and sorting utilities |
| `DynamicProgramming.cpp` | Recursive memoized DP implementation |
| `DynamicPrograming.hpp` | DP function declarations |
| `KnapSackItems.hpp` | Knapsack item data structure |
| `Makefile` | Automated compilation and execution |
| `.gitignore` | Excludes generated build artifacts |

## Build and Run

### Requirements

- C++20-compatible compiler
- GNU Make

### Compile

```bash
make
```

### Compile and Execute

```bash
make run
```

### Run Existing Executable

```bash
./knapsack
```

### Clean Build Artifacts

```bash
make clean
```

### Rebuild

```bash
make clean && make run
```

## Greedy vs. Dynamic Programming

| Property | Greedy | Dynamic Programming |
|---|---|---|
| Time Complexity | O(n log n) | O(nC) |
| Auxiliary Space | Typically O(log n) | O(nC) |
| Guaranteed Optimal | No | Yes |
| Decision Making | Locally optimal | Evaluates both choices |
| Scalability | High | Capacity-dependent |

## Conclusion

Greedy algorithms provide computationally efficient solutions but
cannot guarantee optimality for the general 0-1 Knapsack Problem.

Dynamic programming guarantees an optimal solution at the expense
of additional computational time and memory.

Even selecting the best result from multiple greedy heuristics
does not guarantee an optimal solution.

This project experimentally investigates these differences and
demonstrates the practical trade-offs between computational
efficiency and solution optimality.

## Technologies

- C++20
- Standard Template Library (STL)
- Dynamic Programming
- Greedy Algorithms
- Custom Comparators
- Randomized Testing
- GNU Make

## Author

Sandeep Sawhney