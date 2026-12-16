# Smart Campus Assistant (DSA Semester Project)

- **Student:** Muhammad Zaki
- **Enrollment:** 01-134231-068
- **Class / Section:** BSCS-3A (Solo Project)

Console-based campus assistant written in C++17 for the Data Structures and Algorithms Complex Computing Problem (CCP). Every data structure and algorithm inside the six modules is implemented from scratch as a documented Abstract Data Type without using STL containers (`std::vector`, `std::list`, `std::stack`, `std::queue`, `std::map`, `std::unordered_map`) or `<algorithm>`.

## Project Layout

```text
.
├── Makefile                  # Build targets: all, test, eval, clean
├── STUDY_GUIDE.md            # Study guide explaining every module, ADT, and code details
├── include/
│   ├── Models.h              # Core records (Student, EditAction, ServiceTicket, Course)
│   ├── Stack.h               # Linked LIFO Stack<T> ADT
│   ├── Queue.h               # Linked FIFO Queue<T> ADT
│   ├── MinHeap.h             # Array-backed binary MinHeap<T, Less> ADT
│   ├── StudentList.h         # M1: Doubly linked list + 7 instrumented sorting algorithms
│   ├── ServiceDesk.h         # M2: Two-stack Undo/Redo manager & FIFO ServiceDesk queue
│   ├── LookupEngine.h        # M3: Linear & Binary search (iter/rec) + 3 Hash Table ADTs
│   ├── CourseCatalog.h       # M4: CourseBST (4 traversals) + N-ary Dept/Program hierarchy
│   ├── CampusGraph.h         # M5: Adjacency list graph + DisjointSet + BFS/DFS/Dijkstra/MST
│   ├── HuffmanCodec.h        # M6: Huffman tree + bit-packed encoder/decoder
│   ├── SeedData.h            # Seed datasets (36 students, 16 courses, 16B/29W map, notices)
│   └── Evaluator.h           # Automated unit test & Section 8 benchmark interface
├── src/                      # Module implementations and interactive CLI menu (main.cpp)
├── tests/
│   └── TestRunner.cpp        # 21 ADT correctness tests + Section 8 benchmark tables
└── report/
    ├── report.tex            # XeLaTeX source (Calibri/Consolas Word-style 4-page B&W report)
    ├── report.pdf            # Compiled 4-page PDF report
    └── screenshots/          # Sample interactive console captures
```

## Building and Running

Requires any standard C++17 compiler (`g++` or `clang++`).

```bash
# Compile the binary
make

# Launch the interactive menu-driven Smart Campus Assistant
./campus_assistant
```

### Automated Test & Benchmark Modes

```bash
# Run all 21 ADT correctness unit tests (empty, single-item, duplicate, tombstone, 2-child BST delete)
make test          # equivalent to: ./campus_assistant --test

# Run all Section 8 benchmarks (84 sorting runs, search, hash M=41/73, graph, Huffman)
make eval          # equivalent to: ./campus_assistant --eval
```

## Summary of Test Cases & Seed Datasets

1. **Student Registry (`SeedData::loadStudents`)**: 36 student records across four cohorts (`2021`--`2024`) in unsorted arrival order, including intentional CGPA ties (`3.72`, `3.60`, `3.45`, `3.18`, `2.90`) to verify sort stability in M1 and primary clustering vs. double hashing in M3.
2. **Sorting Matrix (`SeedData::generateSortDataset`)**: Deterministic generator producing 4 input cases (*Random*, *Already Sorted*, *Reverse Sorted*, *Many Duplicates*) across 3 sizes (`N = 50`, `500`, `5000`) tested against Bubble, Insertion, Selection, Shell (Knuth gaps), Merge, Quick (Lomuto with tail-call loop), and Heap Sort.
3. **Hash Collision Benchmarks (`TestRunner.cpp`)**: Inserts the same 36 student IDs into Separate Chaining, Linear Probing, and Double Hashing (`h2(k) = R - (k mod R)`) at `M = 41` (`88%` full) and `M = 73` (`49%` full), plus tombstone deletion tests verifying probe continuity after middle-chain removals.
4. **Course Catalog (`SeedData::loadCourses`)**: 16 courses across 3 departments and 5 degree programs, exercising inorder, preorder, postorder, and level-order BST traversals alongside recursive N-ary tree printing and empty-branch pruning on delete.
5. **Campus Map (`SeedData::loadCampusMap`)**: 16 campus buildings and 29 undirected walkways (`3,745 m` total network length). Compares hop-optimal BFS (`GATE -> NHOST`: 3 walkways, `685 m`) vs. distance-optimal Dijkstra (5 walkways, `490 m`), DFS reachability with live walkway closure toggling, and Kruskal/Prim MST equivalence (`15` walkways, `1,480 m`, saving `60.5%`).
6. **Notice Compression (`SeedData::defaultRegistrarNotice`)**: Two campus advisories (`682` chars and `550` chars, plus empty and single-symbol edge cases) compressed into packed `uint8_t` bitstreams and decoded bit-by-bit through the Huffman tree to confirm lossless recovery.

## Recompiling the Report

If you edit `report/report.tex`, recompile the 4-page PDF with:

```bash
cd report && xelatex report.tex && xelatex report.tex
```
