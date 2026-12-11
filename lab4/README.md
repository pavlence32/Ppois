# Gnome sort. Pigeonhole sort. Directed graph (incidence matrix)

## Implemented functionality

- Generic Gnome sort and Pigeonhole sort for iterator ranges and user-defined objects.
- Sorting numbers and `Student` objects with custom comparators or integer keys.
- A generic directed graph implemented using an incidence matrix.
- Graph operations for adding, removing, and checking vertices and edges.
- Vertex and edge degree calculations.
- Bidirectional, reverse, and const iterators for vertices, edges, incident edges, and outgoing neighbors.
- Removal of vertices and edges through iterators.
- Graph copying, assignment, clearing, and comparison operators.
- Text representation using iterators and `std::for_each`.
- A console menu for demonstrating sorting algorithms and a separate graph demonstration.
- Unit tests written with Catch2 and test coverage measured with gcovr.

## Requirements

- A C++17-compatible compiler
- CMake 3.20 or newer
- Catch2 version 3 for unit tests
- gcovr for coverage reports

## Installation

On macOS, install the development dependencies:

```bash
brew install cmake catch2 gcovr
```

From the `lab4` directory, configure and build each subproject separately:

```bash
cmake -S sorts -B sorts/build -DBUILD_TESTING=ON
cmake --build sorts/build

cmake -S graph -B graph/build -DBUILD_TESTING=ON
cmake --build graph/build
```

To build only the applications, configure with `-DBUILD_TESTING=OFF`.

## Project structure

```text
graph/
  include/DirectedGraph.hpp   — graph declarations
  src/DirectedGraph.tpp       — graph template implementation
  cli/main.cpp                — graph demonstration
  tests/                      — Catch2 unit tests for graph
  build/                      — graph build directory
  CMakeLists.txt
sorts/
  include/sorts/              — sorting declarations
  include/model/Student.hpp   — user-defined class
  src/                        — sorting templates and Student implementation
  cli/main.cpp                — sorting menu
  tests/                      — Catch2 unit tests for sorts
  build/                      — sorts build directory
  CMakeLists.txt
```

Template implementations are stored in `.tpp` files in `src/` and included
from the headers so they can be instantiated for user-defined types.

## Run the applications

Run the sorting menu:

```bash
./sorts/build/sorts_cli
```

Use the console menu to sort numbers or students with Gnome sort and Pigeonhole sort.

Run the directed graph demonstration:

```bash
./graph/build/graph_cli
```

The demonstration creates a graph of cities and prints its vertices, edges,
vertex and edge counts, and the outgoing neighbors of Minsk.

## Run tests

Run the test suites:

```bash
ctest --test-dir sorts/build --output-on-failure
ctest --test-dir graph/build --output-on-failure
```

Build and run tests with coverage enabled:

```bash
cmake -S sorts -B sorts/build -DBUILD_TESTING=ON -DENABLE_COVERAGE=ON
cmake --build sorts/build
ctest --test-dir sorts/build --output-on-failure

cmake -S graph -B graph/build -DBUILD_TESTING=ON -DENABLE_COVERAGE=ON
cmake --build graph/build
ctest --test-dir graph/build --output-on-failure
```

Generate coverage reports on macOS with Apple Clang:

```bash
gcovr --root sorts --object-directory sorts/build \
  --gcov-executable "$(xcrun --find llvm-cov) gcov" \
  --filter 'sorts/src/.*' \
  --print-summary

gcovr --root graph --object-directory graph/build \
  --gcov-executable "$(xcrun --find llvm-cov) gcov" \
  --filter 'graph/src/.*' \
  --print-summary
```

On Linux with GCC, omit the `--gcov-executable` option.

## Implementation notes

- Gnome sort is stable and requires mutable bidirectional iterators.
- Pigeonhole sort is stable and requires forward iterators and integer keys.
  Its configurable `max_buckets` limit defaults to 1,000,000 because large
  key ranges require substantial memory.
- Graph vertices must have unique values. Duplicate vertices and edges are
  not added; self-loops and missing vertex arguments cause exceptions.
- Vertex degree counts incoming and outgoing edges. The degree of an existing
  edge is 2. Adjacency iterators visit outgoing neighbors.
- Graph comparisons use vertex order and the incidence matrix, not graph isomorphism.
- Obtain new iterators after structural changes to the graph. Changes to vertex
  values through iterators must preserve uniqueness.
