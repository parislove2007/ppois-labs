# Lab 4 — Generic Programming: Sorting and Containers

Variant 12. Two mandatory parts:

* **Task 1 — sorting**: generic `heapSort` (heapsort) and `stoogeSort`
  (stooge sort) implemented as function templates over random access
  iterator ranges. They sort plain C arrays and standard dynamic
  collections (`std::vector`) of any built-in or user-defined element
  type; the order is chosen by a comparator functor or lambda, with an
  ascending-order overload that uses `std::less<>`.
* **Task 2 — graph container**: `Graph<T>`, a generic directed graph
  container in the Wirth structure, with a full iterator catalogue
  (bidirectional, const, reverse and const-reverse modifications),
  comparison operators, deep copy assignment and exception-based
  error handling.

## Task 1 — Sorting

| Function | Complexity | Notes |
| --- | --- | --- |
| `sorting::heapSort(first, last[, compare])` | O(n log n) worst case | in-place, not stable |
| `sorting::stoogeSort(first, last[, compare])` | O(n^2.7095) | educational algorithm, recursion over 2/3 subranges |

Both algorithms accept a pair of random access iterators, so the same
template works with a plain array (`heapSort(array, array + size)`) and
with `std::vector` (`heapSort(values.begin(), values.end())`). A
user-defined element type is demonstrated with `demo::Book`, which
provides `operator<` and `operator==`; the console menu also sorts books
by a lambda comparator (by page count, ascending and descending).

## Task 2 — Directed graph container

`graph::Graph<T>` stores vertex values of any type `T` in the Wirth
structure: a singly linked list of vertices, where each vertex owns a
singly linked list of its outgoing edges. The internal representation
is completely hidden: only methods and iterators are public.

Semantics decisions (documented for the defense):

* loops (an edge `u -> u`) are allowed; parallel edges are rejected
  with `DuplicateEdgeException`;
* a vertex value is unique — `addVertex` of an existing value throws
  `DuplicateVertexException`;
* an edge is **incident** to a vertex if the vertex is its source or
  its target, so the incident-edge iterator walks both incoming and
  outgoing edges;
* vertices **adjacent** to a given vertex are the heads of its
  outgoing edges (its adjacency list);
* `degree(v)` = `inDegree(v) + outDegree(v)`;
* `edgeDegree(from, to)` is the number of distinct vertices at the
  ends of the edge: 1 for a loop, 2 otherwise;
* equality (`operator==`) compares vertex and edge sets regardless of
  insertion order; the ordering operators compare the sorted sequences
  of vertices, then edges, lexicographically;
* erasing by iterator returns the iterator to the following element,
  as the standard containers do.

### Iterator catalogue

Every family exists in four modifications — plain, const (`c…`),
reverse (`r…`) and const-reverse (`cr…`). Reverse modifications are
built with the generic adapter `std::reverse_iterator`, the same
technique the standard library uses.

| Family | Category | Dereference | Methods |
| --- | --- | --- | --- |
| Vertex | bidirectional | `T&` / `const T&` | `verticesBegin/End`, `cVerticesBegin/End`, `rVerticesBegin/End`, `crVerticesBegin/End` |
| All edges | bidirectional | `Edge<T>` by value | `edgesBegin/End`, `cEdgesBegin/End`, `rEdgesBegin/End`, `crEdgesBegin/End` |
| Edges incident to a vertex | bidirectional | `Edge<T>` by value | `incidentEdgesBegin/End(v)`, `c…`, `r…`, `cr…` |
| Vertices adjacent to a vertex | bidirectional | `T&` / `const T&` | `adjacentBegin/End(v)`, `c…`, `r…`, `cr…` |
| Vertices adjacent to a vertex | forward | `T&` / `const T&` | `forwardAdjacentBegin/End(v)`, `c…` |

The forward adjacent iterator is the additional unidirectional
modification from the variant 2.1.12 hint: Wirth adjacency lists are
singly linked, so forward traversal is the natural one. A reverse
modification of it is impossible by definition — there is no decrement.

Edge iterators dereference to `Edge<T>`, a pair-of-values wrapper
around `std::pair<T, T>` semantics with `from()` and `to()` accessors.

### Requirements on T

* `operator==` — presence checks and equality;
* `operator<` — graph ordering operators;
* `operator<<` — printing (only if the graph is printed).

### Exceptions

| Class | Thrown when |
| --- | --- |
| `GraphException` | base class of the hierarchy |
| `DuplicateVertexException` | `addVertex` of an existing value |
| `DuplicateEdgeException` | `addEdge` of an existing edge |
| `VertexNotFoundException` | operation on a missing vertex |
| `EdgeNotFoundException` | operation on a missing edge |
| `IteratorException` | dereference or movement past the range bounds |

## Design notes

* **Rule of five.** Deep copy constructor, copy assignment
  (copy-and-swap), move constructor, move assignment and destructor
  are all defined; a moved-from graph is left empty.
* **Singly linked lists and bidirectional iterators.** The Wirth
  structure is singly linked, so a decrement walks from the list head
  to find the previous node — O(V) per operation, documented and
  intentional. A doubly linked structure would be the modified Wirth
  structure (variants 2.1.13/2.1.14).
* **Reverse as a generic adapter.** No hand-written reverse iterators:
  `std::reverse_iterator` wraps any of the bidirectional iterators,
  which is the STL concept the task refers to.
* **`operator<<` through iterators and `std::for_each`.** Text
  representation never touches the internal structure: it composes
  `cVerticesBegin/End` and `cEdgesBegin/End` with the generic
  `std::for_each` algorithm.
* **Header-only templates.** Sorting functions, `Edge`, the iterators
  and `Graph` are templates defined in headers; non-template code
  (`Book`, exceptions) lives in `src/` and builds into `lab4_core`.

## Structure

    lab4/
      include/
        sorting/   heapSort, stoogeSort
        demo/      Book, the user-defined sort element
        graph/     Graph, Edge, iterators, exceptions, Wirth nodes
      src/         non-template implementations
      app/         console menu (separated from the domain)
      tests/       GoogleTest suites

## Build

```sh
cmake -S lab4 -B build
cmake --build build
./build/lab4_app
```

## Tests

```sh
ctest --test-dir build --output-on-failure
```

133 unit tests: sorting of arrays, vectors, strings, books and
comparator orders; graph operations, copies, moves, comparisons and
printing; every iterator family in all four modifications, erase by
iterator, and generic algorithms (`std::for_each`, `std::count_if`,
`std::distance`) over the iterators.

## Coverage

```sh
cmake -S lab4 -B build-cov -DENABLE_COVERAGE=ON
cmake --build build-cov
ctest --test-dir build-cov
gcovr --root . --filter 'lab4/include/' --filter 'lab4/src/' --print-summary build-cov
```

The CI threshold is 90% line coverage; the current result is 96.3%
lines, 99.6% functions (the console application is run once as a smoke
test, so its template instantiations are counted as well).

## Static analysis

```sh
cppcheck --enable=warning,style --error-exitcode=1 \
         --suppress=missingIncludeSystem -I lab4/include \
         lab4/src lab4/app lab4/tests
```

## Sanitizers

```sh
cmake -S lab4 -B build-asan -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -g"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

## Console menu

Sorting commands accept numbers until an empty line; graph commands
take integer vertex values.

```
> heap
Введите числа через пробел (пустая строка — конец): 5 3 1 4 2
Отсортированный массив: 1 2 3 4 5
> addv 1
Вершина добавлена
> addv 2
Вершина добавлена
> adde 1 2
Ребро добавлено
> edges
Рёбра: (1 -> 2)
> incident 2
Инцидентные рёбра: (1 -> 2)
> adjacent 1
Смежные вершины: 2
> print
Graph{vertices: [1 2 ]; edges: [1 -> 2 ]}
> copy
Копия создана через operator= и дополнена вершиной 1000
Копия равна оригиналу: нет
Оригинал меньше изменённой копии: да
Вершин в оригинале не изменилось: 2
> erasei 0
Вершина удалена по итератору
Вершины: 2
> exit
```
