# Programming Abstractions Projects

Four C++ projects from a Programming Abstractions course: **Boggle**, **Huffman**
(compression), **pqueue** (four priority queue implementations), and
**TrailBlazer** (pathfinding + procedural maze/terrain generation).

Every folder here contains only the source files with the actual algorithms
and program logic. Build configs, IDE caches, compiled binaries, and sample
data files have been stripped out so this repo just shows the code.

**None of these will compile as-is.** All four projects are built against
the [Stanford C++ library](https://web.stanford.edu/dept/cs_edu/cppdoc/)
(collections like `Map`/`Set`/`Grid`/`PriorityQueue`, plus console and
graphics helpers such as `console.h`, `simpio.h`, `gwindow.h`) via headers
like `map.h`, `grid.h`, `error.h`, `strlib.h`, and `console.h`. That library
is not included in this repo.

## pqueue

Four different implementations of the same priority queue interface, all
built on the Stanford `PQueue` API:
- `pqueue-vector` — backed by an unsorted vector
- `pqueue-linkedlist` — backed by a sorted singly linked list
- `pqueue-doublylinkedlist` — backed by a sorted doubly linked list
- `pqueue-heap` — backed by a binary heap

## Boggle

`Boggle.cpp` — full game logic for Boggle: board setup, human turn (word
validation against a dictionary/lexicon), and a recursive backtracking
search that finds every valid word the computer can find on the board.

## Huffman

Huffman compression end to end:
- `HuffmanEncoding.cpp/.h` — building the frequency table, constructing the
  Huffman encoding tree, and encoding/decoding bits with it
- `bstream.cpp/.h` — bit-level input/output streams used to read and write
  the compressed format
- `HuffmanEncodingTest.cpp` — the course-provided test harness/driver used
  to exercise the implementation (menu-driven manual/automatic tests,
  compress/decompress/compare)
- `MemoryDiagnostics.cpp/.h`, `HuffmanTypes.h`, `ReferenceHuffmanEncoding.h`
  — supporting types and the test harness's reference-solution hooks

## TrailBlazer

Pathfinding and maze/terrain generation:
- `Trailblazer.cpp/.h` — Dijkstra's algorithm and A* search for shortest
  paths, plus randomized Kruskal's-algorithm maze generation
- `TrailblazerCosts.cpp/.h` — terrain traversal costs and A* heuristics
- `WorldGenerator.cpp/.h` — procedurally generates the random terrains and
  mazes that get searched
- `TrailblazerGraphics.cpp/.h` — draws the search/maze-generation process
  to the graphics window
- `TrailblazerTypes.h/.cpp`, `TrailblazerConstants.h` — shared types and
  constants
- `TrailblazerPQueue.h` — a priority queue with a `decreaseKey` operation,
  used to implement Dijkstra/A* efficiently


