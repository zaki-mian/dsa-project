#include "../include/Evaluator.h"
#include "../include/Models.h"
#include "../include/Stack.h"
#include "../include/Queue.h"
#include "../include/MinHeap.h"
#include "../include/StudentList.h"
#include "../include/ServiceDesk.h"
#include "../include/LookupEngine.h"
#include "../include/CourseCatalog.h"
#include "../include/CampusGraph.h"
#include "../include/HuffmanCodec.h"
#include "../include/SeedData.h"
#include <iostream>
#include <iomanip>
#include <sstream>

namespace {

struct IntLess {
    bool operator()(int a, int b) const { return a < b; }
};

bool isSortedAsc(const int* arr, int n) {
    for (int i = 1; i < n; ++i) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}

struct TestLogger {
    int passed;
    int failed;
    bool verbose;

    explicit TestLogger(bool v) : passed(0), failed(0), verbose(v) {
        if (verbose) {
            std::cout << "\nADT Correctness Tests (Empty, Single-Item and Standard Cases)\n\n";
            std::cout << "  " << std::left
                      << std::setw(25) << "ADT / Operation"
                      << std::setw(28) << "Input Case"
                      << std::setw(25) << "Expected"
                      << std::setw(25) << "Actual"
                      << "Result\n";
        }
    }

    void check(const std::string& op, const std::string& input,
               const std::string& expected, const std::string& actual) {
        bool ok = (expected == actual);
        if (ok) ++passed;
        else ++failed;

        if (verbose) {
            std::cout << "  " << std::left
                      << std::setw(25) << op
                      << std::setw(28) << input
                      << std::setw(25) << expected
                      << std::setw(25) << actual
                      << (ok ? "PASS" : "FAIL") << "\n";
        }
    }
};

} // namespace

namespace Evaluator {

bool runAllAdtTests(bool verbose) {
    TestLogger log(verbose);

    // 1. Stack<int> ADT: empty, single-item, LIFO multi-item
    {
        Stack<int> st;
        int out = -1;
        log.check("Stack::pop (empty)", "empty stack", "false, size=0",
                  std::string(st.pop(out) ? "true" : "false") + ", size=" + std::to_string(st.size()));
        st.push(42);
        int pk = 0;
        st.peek(pk);
        bool p1 = st.pop(out);
        log.check("Stack::push/peek/pop", "single item (42)", "peek=42, pop=42, empty",
                  "peek=" + std::to_string(pk) + ", pop=" + std::to_string(out) +
                  (p1 && st.isEmpty() ? ", empty" : ", non-empty"));
        st.push(10);
        st.push(20);
        st.push(30);
        int a = 0, b = 0;
        st.pop(a);
        st.pop(b);
        log.check("Stack::LIFO order", "push 10,20,30; pop x2", "30 then 20, rem=1",
                  std::to_string(a) + " then " + std::to_string(b) + ", rem=" + std::to_string(st.size()));
    }

    // 2. Queue<int> ADT: empty, single-item, FIFO multi-item
    {
        Queue<int> q;
        int out = -1;
        log.check("Queue::dequeue (empty)", "empty queue", "false, size=0",
                  std::string(q.dequeue(out) ? "true" : "false") + ", size=" + std::to_string(q.size()));
        q.enqueue(77);
        int pk = 0;
        q.peek(pk);
        q.dequeue(out);
        log.check("Queue::enq/peek/deq", "single item (77)", "peek=77, deq=77, empty",
                  "peek=" + std::to_string(pk) + ", deq=" + std::to_string(out) +
                  (q.isEmpty() ? ", empty" : ", non-empty"));
        q.enqueue(1);
        q.enqueue(2);
        q.enqueue(3);
        int f1 = 0, f2 = 0;
        q.dequeue(f1);
        q.dequeue(f2);
        log.check("Queue::FIFO order", "enq 1,2,3; deq x2", "1 then 2, rem=1",
                  std::to_string(f1) + " then " + std::to_string(f2) + ", rem=" + std::to_string(q.size()));
    }

    // 3. MinHeap<int> ADT: empty, single-item, priority extraction
    {
        MinHeap<int, IntLess> hp;
        int out = -1;
        log.check("MinHeap::extractMin", "empty heap", "false",
                  hp.extractMin(out) ? "true" : "false");
        hp.insert(19);
        hp.extractMin(out);
        log.check("MinHeap::single item", "insert(19)->extract", "19, empty=true",
                  std::to_string(out) + ", empty=" + (hp.isEmpty() ? "true" : "false"));
        int vals[5] = {40, 12, 35, 7, 12};
        for (int i = 0; i < 5; ++i) hp.insert(vals[i]);
        int e1 = 0, e2 = 0, e3 = 0;
        hp.extractMin(e1);
        hp.extractMin(e2);
        hp.extractMin(e3);
        log.check("MinHeap::ordering", "insert 40,12,35,7,12", "7,12,12",
                  std::to_string(e1) + "," + std::to_string(e2) + "," + std::to_string(e3));
    }

    // 4. StudentList (Doubly Linked List) + All 7 Sorts + EditHistory Undo/Redo
    {
        StudentList list;
        Student found;
        log.check("StudentList::remove", "empty list (ID 101)", "false",
                  list.removeById(101) ? "true" : "false");
        list.insert(Student(205, "Zara", 3.50));
        bool dup = list.insert(Student(205, "Duplicate", 2.10));
        bool okFind = list.findById(205, found);
        bool okDel = list.removeById(205);
        log.check("StudentList::1-item+dup", "ins 205, dup 205, del", "dup=0,find=1,empty=1",
                  "dup=" + std::to_string(dup) + ",find=" + std::to_string(okFind) +
                  ",empty=" + std::to_string(okDel && list.isEmpty()));

        // Verify all 7 sorting algorithms sort identical random array accurately
        bool all7Ok = true;
        for (int a = 0; a < 7; ++a) {
            int sample[25];
            SeedData::generateSortDataset(sample, 25, 0);
            SortStats st;
            Sorter<int, IntLess>::run(sample, 25, static_cast<SortAlgorithm>(a), IntLess(), st);
            if (!isSortedAsc(sample, 25)) all7Ok = false;
        }
        log.check("Sorter::all 7 algs", "25 random ints each", "7/7 sorted ascending",
                  all7Ok ? "7/7 sorted ascending" : "sort mismatch");

        // Undo & Redo round-trip
        EditHistory hist;
        Student s1(301, "Bilal", 3.20);
        list.insert(s1);
        hist.record(EditAction(EDIT_INSERT, Student(), s1));
        std::string msg;
        hist.undo(list, msg);
        bool goneAfterUndo = !list.findById(301, found);
        hist.redo(list, msg);
        bool backAfterRedo = list.findById(301, found);
        log.check("EditHistory::undo/redo", "insert->undo->redo", "undoGone=1,redoBack=1",
                  "undoGone=" + std::to_string(goneAfterUndo) + ",redoBack=" + std::to_string(backAfterRedo));
    }

    // 5. LookupEngine (Linear & Binary Search + 3 Hash Collision Techniques)
    {
        Student emptyArr[1];
        Student out;
        int comps = 0;
        bool bEmpty = LookupEngine::binarySearchIterative(emptyArr, 0, 100, out, comps);
        Student oneArr[1] = {Student(500, "Single", 3.90)};
        bool bOne = LookupEngine::binarySearchRecursive(oneArr, 1, 500, out, comps);
        log.check("BinarySearch::edge", "n=0 miss; n=1 hit(500)", "n0=0, n1=1 (1 comp)",
                  "n0=" + std::to_string(bEmpty) + ", n1=" + std::to_string(bOne) +
                  " (" + std::to_string(comps) + " comp)");

        ChainingHashTable ch(11);
        OpenAddressingHashTable lp(11, PROBE_LINEAR);
        OpenAddressingHashTable dh(11, PROBE_DOUBLE_HASH);
        // Keys 22, 33, 44 all hash to slot 0 mod 11 -> forced 3-way collision
        Student k1(22, "A", 3.0), k2(33, "B", 3.1), k3(44, "C", 3.2);
        ch.insert(k1); ch.insert(k2); ch.insert(k3);
        lp.insert(k1); lp.insert(k2); lp.insert(k3);
        dh.insert(k1); dh.insert(k2); dh.insert(k3);
        lp.remove(33); // Tombstone test: 44 must still be reachable past deleted 33!
        dh.remove(33);
        Student rCh, rLp, rDh;
        bool ok = ch.search(44, rCh) && lp.search(44, rLp) && dh.search(44, rDh) && !lp.search(33, rLp);
        log.check("HashTables::tombstone", "22,33,44 mod 11; del 33", "find(44)=1,find(33)=0",
                  ok ? "find(44)=1,find(33)=0" : "probe chain broken");
    }

    // 6. CourseBST: empty, single-node delete, 2-child root delete
    {
        CourseBST bst;
        Course c;
        log.check("CourseBST::empty", "search & remove on empty", "search=0, remove=0",
                  "search=" + std::to_string(bst.search("CS-101", c)) +
                  ", remove=" + std::to_string(bst.remove("CS-101")));
        bst.insert(Course("CS-200", "DSA", 4, "CS", "BSCS"));
        bst.insert(Course("CS-100", "PF",  4, "CS", "BSCS"));
        bst.insert(Course("CS-300", "OS",  3, "CS", "BSCS"));
        bst.insert(Course("CS-250", "DB",  3, "CS", "BSCS"));
        bst.remove("CS-200"); // 2-child root deletion -> replaced by CS-250
        log.check("CourseBST::2-child del", "ins 200,100,300,250;del 200", "CS-100,CS-250,CS-300",
                  bst.inorderCodeSequence());
    }

    // 7. CampusGraph: BFS vs Dijkstra & Kruskal == Prim MST
    {
        CampusGraph g;
        SeedData::loadCampusMap(g);
        RouteResult bfsR, dijR;
        g.bfsFewestWalkways(0, 11, bfsR);
        g.dijkstraShortest(0, 11, dijR);
        MSTResult kr, pr;
        g.kruskalMST(kr);
        g.primMST(pr, 0);
        log.check("CampusGraph::BFS/Dijk", "GATE(0)->NHOST(11)", "BFS<=hops, Dijk<=dist",
                  (bfsR.hopCount <= dijR.hopCount && dijR.totalMetres <= bfsR.totalMetres)
                      ? "BFS<=hops, Dijk<=dist" : "invalid optimality");
        log.check("CampusGraph::MST match", "Kruskal vs Prim (16V)", "15 edges, equal weight",
                  std::to_string(kr.edgeCount) + " edges, " +
                  (kr.mstMetres == pr.mstMetres ? "equal weight" : "mismatch"));
    }

    // 8. HuffmanCodec: empty, single repeated symbol, 692-char registrar notice
    {
        HuffmanCodec hc;
        CompressionStats sEmpty = hc.compressAndVerify("");
        CompressionStats sOne = hc.compressAndVerify("AAAAAAA");
        CompressionStats sFull = hc.compressAndVerify(SeedData::defaultRegistrarNotice());
        bool okEdge = sEmpty.losslessVerified && sOne.losslessVerified && (sOne.compressedBits == 7);
        log.check("Huffman::edge cases", "empty \"\" & \"AAAAAAA\"", "lossless=1, 7 bits",
                  okEdge ? "lossless=1, 7 bits" : "failed edge case");
        log.check("Huffman::692-ch notice", "Registrar notice", "lossless=1, ratio<0.65",
                  (sFull.losslessVerified && sFull.compressionRatio < 0.65)
                      ? "lossless=1, ratio<0.65" : "failed ratio/decode");
    }

    if (verbose) {
        std::cout << "\n  Total: " << log.passed << " passed, " << log.failed << " failed.\n";
    }
    return log.failed == 0;
}

void runSection8Benchmarks() {
    std::cout << "\nEvaluation and Complexity Benchmarks\n";

    // 1. SORTING BENCHMARK (7 Algorithms x 4 Cases x 3 Sizes: 50, 500, 5000)
    const int sizes[3] = {50, 500, 5000};
    std::cout << "\n1. Sorting Evaluation (Comparisons / Swaps)\n";
    for (int sIdx = 0; sIdx < 3; ++sIdx) {
        int n = sizes[sIdx];
        std::cout << "\n  Input Size N = " << n << "\n";
        std::cout << "  " << std::left << std::setw(21) << "Algorithm"
                  << std::right << std::setw(22) << "Random (C / S)"
                  << std::setw(22) << "Sorted (C / S)"
                  << std::setw(24) << "Reverse (C / S)"
                  << std::setw(23) << "Duplicates (C / S)" << "\n";

        int* base = new int[n];
        int* work = new int[n];

        for (int alg = 0; alg < 7; ++alg) {
            std::cout << "  " << std::left << std::setw(21)
                      << StudentList::algorithmName(static_cast<SortAlgorithm>(alg));
            for (int cType = 0; cType < 4; ++cType) {
                SeedData::generateSortDataset(base, n, cType);
                for (int i = 0; i < n; ++i) work[i] = base[i];

                SortStats st;
                Sorter<int, IntLess>::run(work, n, static_cast<SortAlgorithm>(alg), IntLess(), st);

                std::ostringstream cell;
                cell << st.comparisons << "/" << st.swaps;
                int w = (cType == 2) ? 24 : ((cType == 3) ? 23 : 22);
                std::cout << std::right << std::setw(w) << cell.str();
            }
            std::cout << "\n";
        }

        delete[] base;
        delete[] work;
    }

    // 2. SEARCHING BENCHMARK (Linear vs Iterative Binary vs Recursive Binary on 36 Students)
    StudentList list;
    SeedData::loadStudents(list);
    Student* unsortedArr = nullptr;
    int nStud = 0;
    list.exportArray(unsortedArr, nStud);

    list.sort(SORT_BY_ID, ALG_MERGE);
    Student* sortedArr = nullptr;
    list.exportArray(sortedArr, nStud);

    struct SearchProbeCase {
        const char* label;
        int targetId;
    };
    const SearchProbeCase searchCases[] = {
        {"First arrival ID (231042)",   231042},
        {"Middle sorted ID (221090)",   221090},
        {"Last arrival ID (221087)",    221087},
        {"Max ID boundary (241090)",    241090},
        {"Non-existent ID (999999)",    999999}
    };

    std::cout << "\n2. Searching Evaluation on N = " << nStud << " Student Records\n";
    std::cout << "  " << std::left << std::setw(28) << "Query Case"
              << std::right << std::setw(10) << "Found"
              << std::setw(16) << "Linear Comps"
              << std::setw(18) << "Binary-Iter"
              << std::setw(18) << "Binary-Rec" << "\n";

    for (int i = 0; i < 5; ++i) {
        Student out;
        int cLin = 0, cBinIt = 0, cBinRec = 0;
        bool f1 = LookupEngine::linearSearch(unsortedArr, nStud, searchCases[i].targetId, out, cLin);
        LookupEngine::binarySearchIterative(sortedArr, nStud, searchCases[i].targetId, out, cBinIt);
        LookupEngine::binarySearchRecursive(sortedArr, nStud, searchCases[i].targetId, out, cBinRec);

        std::cout << "  " << std::left << std::setw(28) << searchCases[i].label
                  << std::right << std::setw(10) << (f1 ? "Yes" : "No")
                  << std::setw(16) << cLin
                  << std::setw(18) << cBinIt
                  << std::setw(18) << cBinRec << "\n";
    }

    // 3. HASHING BENCHMARK (3 Collision Techniques at Two Table Sizes: M = 41 and M = 73)
    const int tableSizes[2] = {41, 73};
    std::cout << "\n3. Hashing Collision and Probe Comparison (Inserting " << nStud << " Student IDs)\n";
    std::cout << "  " << std::left << std::setw(12) << "Table Size"
              << std::setw(12) << "Load(alpha)"
              << std::setw(24) << "Collision Technique"
              << std::right << std::setw(12) << "Collisions"
              << std::setw(14) << "InsertProbes"
              << std::setw(12) << "MaxProbe"
              << std::setw(14) << "LookupProbes" << "\n";

    for (int t = 0; t < 2; ++t) {
        int M = tableSizes[t];
        ChainingHashTable ch(M);
        OpenAddressingHashTable lp(M, PROBE_LINEAR);
        OpenAddressingHashTable dh(M, PROBE_DOUBLE_HASH);

        for (int i = 0; i < nStud; ++i) {
            ch.insert(unsortedArr[i]);
            lp.insert(unsortedArr[i]);
            dh.insert(unsortedArr[i]);
        }

        int lookCh = 0, lookLp = 0, lookDh = 0;
        for (int i = 0; i < nStud; ++i) {
            Student tmp;
            int p = 0;
            ch.search(unsortedArr[i].id, tmp, &p); lookCh += p;
            lp.search(unsortedArr[i].id, tmp, &p); lookLp += p;
            dh.search(unsortedArr[i].id, tmp, &p); lookDh += p;
        }

        double alpha = static_cast<double>(nStud) / static_cast<double>(M);
        std::ostringstream aStr;
        aStr << std::fixed << std::setprecision(2) << alpha;

        auto printRow = [&](const std::string& name, const HashMetrics& m, int lookupSum) {
            std::cout << "  M = " << std::left << std::setw(8) << M
                      << std::setw(12) << aStr.str()
                      << std::setw(24) << name
                      << std::right << std::setw(12) << m.collisions
                      << std::setw(14) << m.totalInsertProbes
                      << std::setw(12) << m.maxProbeLength
                      << std::setw(14) << lookupSum << "\n";
        };

        printRow("Separate Chaining", ch.getMetrics(), lookCh);
        printRow("Linear Probing", lp.getMetrics(), lookLp);
        printRow("Double Hashing (R=" + std::to_string(dh.secondaryPrime()) + ")", dh.getMetrics(), lookDh);
        if (t == 0) std::cout << "\n";
    }

    delete[] unsortedArr;
    delete[] sortedArr;

    // 4. CAMPUS GRAPH BENCHMARK (BFS vs Dijkstra & Spanning Tree Savings)
    CampusGraph graph;
    SeedData::loadCampusMap(graph);
    std::cout << "\n4. Campus Graph Routing and Minimum Spanning Tree (" << graph.numBuildings()
              << " Buildings, " << graph.numWalkways() << " Walkways)\n";

    const int pairs[3][2] = {{0, 11}, {0, 14}, {9, 10}};
    for (int i = 0; i < 3; ++i) {
        RouteResult bfsR, dijR;
        graph.bfsFewestWalkways(pairs[i][0], pairs[i][1], bfsR);
        graph.dijkstraShortest(pairs[i][0], pairs[i][1], dijR);
        std::cout << "\n  Route Pair: " << graph.buildingLabel(pairs[i][0])
                  << " -> " << graph.buildingLabel(pairs[i][1]) << "\n";
        graph.printRoute("  BFS (Fewest Walkways)", bfsR);
        graph.printRoute("  Dijkstra (Shortest Distance)", dijR);
    }

    MSTResult kruskal, prim;
    graph.kruskalMST(kruskal);
    graph.primMST(prim, 0);
    std::cout << "\n";
    graph.printMST("Kruskal's Union-Find", kruskal);
    std::cout << "  Cross-check with Prim's MinHeap MST: " << prim.mstMetres << " m across "
              << prim.edgeCount << " edges ("
              << (prim.mstMetres == kruskal.mstMetres ? "exact match" : "differs") << ")\n";

    // 5. HUFFMAN NOTICE COMPRESSION BENCHMARK
    HuffmanCodec codec;
    std::cout << "\n5. Notice Compression Evaluation (Huffman Coding)\n";
    CompressionStats st1 = codec.compressAndVerify(SeedData::defaultRegistrarNotice());
    std::cout << "  Notice A (Registrar Exam Schedule):\n";
    codec.printSummary(st1);
    std::cout << "\n  Top 10 Symbol Codes for Notice A:\n";
    codec.printCodeTable(10);

    CompressionStats st2 = codec.compressAndVerify(SeedData::secondaryMaintenanceNotice());
    std::cout << "\n  Notice B (Fiber Maintenance Advisory):\n";
    codec.printSummary(st2);
}

} // namespace Evaluator
