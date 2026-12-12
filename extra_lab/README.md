# Extra Lab — Fibonacci Heap and Breadth-First Search (Variant 5)

Variant 5 of the additional assignment combines two mandatory components:

* **Data structure #5 — Fibonacci Heap (`heap::FibonacciHeap<T>`)**: a generic
  min-heap built from a circular doubly linked root list of heap-ordered trees
  with lazy consolidation and cascading cuts.
* **Algorithm #5 — Breadth-First Search (`bfs::breadthFirstSearch`)**: a
  generic layer-by-layer graph traversal using a FIFO queue, finding shortest
  paths in unweighted graphs, distances, parent trees, and connected
  components.

## Part 1 — Fibonacci Heap

`heap::FibonacciHeap<T>` maintains a collection of min-heap-ordered trees.
Internal node pointers are hidden behind an encapsulated `NodeHandle<T>` so
callers can run `decreaseKey` and `remove` without touching raw pointers.

### Complexity

| Operation | Amortized time | Worst-case time | Notes |
| --- | --- | --- | --- |
| `insert(key)` | O(1) | O(1) | Inserts a single-node tree into the root list |
| `minimum()` | O(1) | O(1) | Direct access via `min_` pointer |
| `merge(other)` | O(1) | O(1) | Splices two circular root lists |
| `decreaseKey(h, key)` | O(1) | O(log n) | Cuts violating subtree + cascading cut on marked parents |
| `extractMin()` | O(log n) | O(n) | Promotes children of `min_`, then consolidates equal degrees |
| `remove(h)` | O(log n) | O(n) | Cuts node to root, forces `min_`, extracts (no `-inf` needed) |

Space complexity: **O(n)** (one `FibonacciNode<T>` per element).

### Invariants

1. **Min-heap property**: every child's key is greater than or equal to its
   parent's key (`parent->key <= child->key`).
2. **Circular root list & `min_`**: all roots form a circular doubly linked
   list; `min_` always points to the root with the minimum key (`nullptr` when
   empty).
3. **Unique root degrees after `consolidate()`**: `extractMin` merges any two
   roots of equal degree until all root degrees are distinct.
4. **Marking & cascading cuts**: a non-root node may lose at most one child
   (`marked = true`); losing a second child cuts the node itself into the root
   list and clears `marked`. This bounds the maximum degree by O(log n).

## Part 2 — Breadth-First Search (BFS)

`bfs::Graph<T>` stores adjacency lists in insertion order (supporting both
directed and undirected graphs). `bfs::breadthFirstSearch(graph, start)` visits
vertices layer by layer via `std::queue<T>`.

| Function | Time | Space | Description |
| --- | --- | --- | --- |
| `breadthFirstSearch(g, start)` | O(V + E) | O(V) | Visit order, shortest distances, parent map |
| `shortestPath(g, start, target)` | O(V + E) | O(V) | Reconstructs shortest unweighted path |
| `isReachable(g, start, target)` | O(V + E) | O(V) | Reachability query |
| `connectedComponents(g)` | O(V + E) | O(V) | Partitions graph into connected components |

## Structure

    extra_lab/
      include/
        extra/   ExtraExceptions.h
        heap/    FibonacciNode.h, FibonacciHeap.h
        bfs/     Graph.h, BreadthFirstSearch.h
      src/       non-template exception implementations
      app/       console menu (separated from domain logic)
      tests/     GoogleTest unit tests
      Doxyfile   Doxygen documentation config

## Build

```sh
cmake -S extra_lab -B build-extra
cmake --build build-extra
./build-extra/extra_lab_app
```

## Tests & Coverage

```sh
cmake -S extra_lab -B build-extra-cov -DENABLE_COVERAGE=ON
cmake --build build-extra-cov
ctest --test-dir build-extra-cov --output-on-failure
gcovr --root . --filter 'extra_lab/include/' --filter 'extra_lab/src/' --print-summary build-extra-cov
```

## Static analysis & Sanitizers

```sh
cppcheck --enable=warning,style --error-exitcode=1 --suppress=missingIncludeSystem \
         -I extra_lab/include extra_lab/src extra_lab/app extra_lab/tests

cmake -S extra_lab -B build-extra-asan -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -g"
cmake --build build-extra-asan
ctest --test-dir build-extra-asan --output-on-failure
```

## Documentation

```sh
cd extra_lab && doxygen Doxyfile
```

## Console menu example

```
> hins 20
> hins 10
> hins 30
> hins 5
> hprint
> hext
> hdec 3 2
> hmin
> adde 1 2
> adde 1 3
> adde 2 4
> adde 3 5
> adde 4 5
> bfs 1
> path 1 5
> comps
> exit
```
