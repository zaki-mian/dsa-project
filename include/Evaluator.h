#ifndef EVALUATOR_H
#define EVALUATOR_H

namespace Evaluator {

// Runs ADT correctness tests across all custom ADTs (including empty & single-item cases).
// Prints formatted Input / Expected / Actual / Status table and returns true if 100% pass.
bool runAllAdtTests(bool verbose = true);

// Runs all five quantitative benchmark tables required by Section 8 of the specification:
// Sorting (7 algs x 4 cases x 3 sizes), Searching, Hashing (3 methods x 2 table sizes),
// Campus Graph (BFS vs Dijkstra & Kruskal vs Prim MST), and Huffman Compression.
void runSection8Benchmarks();

} // namespace Evaluator

#endif
