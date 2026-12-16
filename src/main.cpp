#include "../include/Models.h"
#include "../include/StudentList.h"
#include "../include/ServiceDesk.h"
#include "../include/LookupEngine.h"
#include "../include/CourseCatalog.h"
#include "../include/CampusGraph.h"
#include "../include/HuffmanCodec.h"
#include "../include/SeedData.h"
#include "../include/Evaluator.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>

namespace {

struct AppContext {
    StudentList students;
    EditHistory history;
    ServiceDesk desk;
    ChainingHashTable chainHT;
    OpenAddressingHashTable linearHT;
    OpenAddressingHashTable doubleHT;
    CourseBST courseBst;
    AcademicHierarchy hierarchy;
    CampusGraph campus;
    HuffmanCodec huffman;

    AppContext()
        : chainHT(41),
          linearHT(41, PROBE_LINEAR),
          doubleHT(41, PROBE_DOUBLE_HASH),
          hierarchy("University Academic Structure") {
        SeedData::loadStudents(students);
        SeedData::syncHashTables(students, chainHT, linearHT, doubleHT);
        SeedData::loadServiceTickets(desk, students);
        SeedData::loadCourses(courseBst, hierarchy);
        SeedData::loadCampusMap(campus);
    }

    void resyncIndexes() {
        SeedData::syncHashTables(students, chainHT, linearHT, doubleHT);
    }
};

std::string readLineTrimmed(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return "";
    size_t start = 0;
    while (start < line.size() && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r')) {
        ++start;
    }
    size_t end = line.size();
    while (end > start && (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r')) {
        --end;
    }
    return line.substr(start, end - start);
}

bool readInt(const std::string& prompt, int& out) {
    std::string s = readLineTrimmed(prompt);
    if (s.empty()) return false;
    std::istringstream iss(s);
    char extra = 0;
    if (!(iss >> out) || (iss >> extra)) return false;
    return true;
}

bool readDouble(const std::string& prompt, double& out) {
    std::string s = readLineTrimmed(prompt);
    if (s.empty()) return false;
    std::istringstream iss(s);
    char extra = 0;
    if (!(iss >> out) || (iss >> extra)) return false;
    return true;
}

int resolveBuildingInput(const CampusGraph& g, const std::string& prompt) {
    std::string raw = readLineTrimmed(prompt);
    if (raw.empty()) return -1;
    std::istringstream iss(raw);
    int numericId = -1;
    char extra = 0;
    if ((iss >> numericId) && !(iss >> extra)) {
        if (numericId >= 0 && numericId < g.numBuildings()) return numericId;
        return -1;
    }
    return g.findBuildingByCode(raw);
}

void menuStudentRecords(AppContext& app) {
    while (true) {
        std::cout << "\nStudent Records (" << app.students.size() << " total)\n"
                  << "  1. Display all records\n"
                  << "  2. Insert new student record\n"
                  << "  3. Delete student by ID\n"
                  << "  4. Update student CGPA\n"
                  << "  5. Search by ID or name\n"
                  << "  6. Sort records\n"
                  << "  0. Back\n";

        int ch = -1;
        if (!readInt("Choice: ", ch)) continue;
        if (ch == 0) break;

        if (ch == 1) {
            std::cout << "\n";
            app.students.display();
        } else if (ch == 2) {
            int id = 0;
            double cgpa = 0.0;
            if (!readInt("  Student ID: ", id) || id <= 0) {
                std::cout << "  Invalid ID.\n";
                continue;
            }
            std::string name = readLineTrimmed("  Full Name: ");
            if (name.empty() || !readDouble("  CGPA (0.00 to 4.00): ", cgpa) || cgpa < 0.0 || cgpa > 4.0) {
                std::cout << "  Invalid name or CGPA out of range.\n";
                continue;
            }
            Student s(id, name, cgpa);
            if (app.students.insert(s)) {
                app.history.record(EditAction(EDIT_INSERT, Student(), s));
                app.resyncIndexes();
                std::cout << "  Added ID " << id << " (" << name << ").\n";
            } else {
                std::cout << "  Duplicate ID " << id << " already exists.\n";
            }
        } else if (ch == 3) {
            int id = 0;
            if (!readInt("  Student ID to delete: ", id)) continue;
            Student removed;
            if (app.students.removeById(id, &removed)) {
                app.history.record(EditAction(EDIT_DELETE, removed, Student()));
                app.resyncIndexes();
                std::cout << "  Deleted ID " << id << " (" << removed.name << ").\n";
            } else {
                std::cout << "  No student found with ID " << id << ".\n";
            }
        } else if (ch == 4) {
            int id = 0;
            double cgpa = 0.0;
            if (!readInt("  Student ID: ", id) || !readDouble("  New CGPA (0.00 to 4.00): ", cgpa)) continue;
            Student before;
            if (app.students.updateCgpa(id, cgpa, &before)) {
                Student after = before;
                after.cgpa = cgpa;
                app.history.record(EditAction(EDIT_UPDATE_CGPA, before, after));
                app.resyncIndexes();
                std::cout << "  Updated CGPA for " << before.name << " from " << std::fixed
                          << std::setprecision(2) << before.cgpa << " to " << cgpa << ".\n";
            } else {
                std::cout << "  Could not update record.\n";
            }
        } else if (ch == 5) {
            std::string q = readLineTrimmed("  Enter ID or name: ");
            if (q.empty()) continue;
            std::istringstream iss(q);
            int id = 0;
            char extra = 0;
            if ((iss >> id) && !(iss >> extra)) {
                Student found;
                int comps = 0;
                if (app.students.findById(id, found, &comps)) {
                    std::cout << "  Found in " << comps << " comparisons: "
                              << found.id << "  " << found.name << "  CGPA "
                              << std::fixed << std::setprecision(2) << found.cgpa << "\n";
                } else {
                    std::cout << "  ID " << id << " not found (" << comps << " comparisons).\n";
                }
            } else {
                std::cout << "\n";
                int hits = app.students.searchByName(q, true);
                if (hits == 0) std::cout << "  No records matching \"" << q << "\".\n";
            }
        } else if (ch == 6) {
            std::cout << "  Sort by: 1. ID   2. Name   3. CGPA\n";
            int fk = 0;
            if (!readInt("  Field: ", fk) || fk < 1 || fk > 3) continue;

            std::cout << "  Algorithm:\n"
                      << "    1. Bubble Sort      2. Insertion Sort   3. Selection Sort\n"
                      << "    4. Shell Sort       5. Merge Sort       6. Quick Sort\n"
                      << "    7. Heap Sort\n";
            int ak = 0;
            if (!readInt("  Algorithm: ", ak) || ak < 1 || ak > 7) continue;

            SortField sf = static_cast<SortField>(fk - 1);
            SortAlgorithm sa = static_cast<SortAlgorithm>(ak - 1);
            SortStats st;
            app.students.sort(sf, sa, &st);
            std::cout << "\n  Sorted " << app.students.size() << " records by "
                      << StudentList::fieldName(sf) << " using " << StudentList::algorithmName(sa)
                      << " (" << st.comparisons << " comparisons, " << st.swaps << " swaps/moves).\n\n";
            app.students.display(10);
        }
    }
}

void menuUndoAndServiceDesk(AppContext& app) {
    while (true) {
        std::cout << "\nUndo/Redo and Service Desk\n"
                  << "  Undo available: " << app.history.undoCount()
                  << " | Redo available: " << app.history.redoCount()
                  << " | Pending tickets: " << app.desk.pendingCount()
                  << " | Served: " << app.desk.servedCount() << "\n"
                  << "  1. Undo last student edit\n"
                  << "  2. Redo student edit\n"
                  << "  3. Submit service desk request\n"
                  << "  4. View next request\n"
                  << "  5. Serve next request\n"
                  << "  6. Show all pending requests\n"
                  << "  0. Back\n";

        int ch = -1;
        if (!readInt("Choice: ", ch)) continue;
        if (ch == 0) break;

        if (ch == 1) {
            std::string msg;
            if (app.history.undo(app.students, msg)) app.resyncIndexes();
            std::cout << "  " << msg << "\n";
        } else if (ch == 2) {
            std::string msg;
            if (app.history.redo(app.students, msg)) app.resyncIndexes();
            std::cout << "  " << msg << "\n";
        } else if (ch == 3) {
            int sid = 0;
            if (!readInt("  Student ID: ", sid) || sid <= 0) {
                std::cout << "  Invalid Student ID.\n";
                continue;
            }
            Student s;
            std::string sname = "Unlisted";
            if (app.chainHT.search(sid, s)) {
                sname = s.name;
                std::cout << "  Student: " << sname << "\n";
            }
            std::string cat = readLineTrimmed("  Category (Transcript / Fee Voucher / ID Card / Hostel): ");
            std::string note = readLineTrimmed("  Request note: ");
            if (cat.empty()) cat = "General";
            int tno = app.desk.submit(sid, sname, cat, note);
            std::cout << "  Created ticket #" << tno << " (position " << app.desk.pendingCount() << " in queue).\n";
        } else if (ch == 4) {
            ServiceTicket next;
            if (app.desk.viewNext(next)) {
                std::cout << "  Next ticket: #" << next.ticketNo << " | ID " << next.studentId
                          << " (" << next.studentName << ") | " << next.category << " - " << next.note << "\n";
            } else {
                std::cout << "  Queue is empty.\n";
            }
        } else if (ch == 5) {
            ServiceTicket served;
            if (app.desk.serveNext(served)) {
                std::cout << "  Served ticket #" << served.ticketNo << " for " << served.studentName
                          << " (" << served.category << "). Waiting: " << app.desk.pendingCount() << "\n";
            } else {
                std::cout << "  No pending requests.\n";
            }
        } else if (ch == 6) {
            std::cout << "\n";
            app.desk.displayPending();
        }
    }
}

void menuFastLookup(AppContext& app) {
    while (true) {
        std::cout << "\nFast Student Lookup\n"
                  << "  1. Look up Student ID (compare search and hashing methods)\n"
                  << "  2. Compare hash table collisions at sizes 41 and 73\n"
                  << "  0. Back\n";

        int ch = -1;
        if (!readInt("Choice: ", ch)) continue;
        if (ch == 0) break;

        if (ch == 1) {
            int target = 0;
            if (!readInt("  Student ID: ", target)) continue;

            Student* rawArr = nullptr;
            int n = 0;
            app.students.exportArray(rawArr, n);

            Student* sortedArr = new Student[n > 0 ? n : 1];
            for (int i = 0; i < n; ++i) sortedArr[i] = rawArr[i];
            struct IdAsc {
                bool operator()(const Student& a, const Student& b) const { return a.id < b.id; }
            };
            SortStats sortSt;
            Sorter<Student, IdAsc>::run(sortedArr, n, ALG_MERGE, IdAsc(), sortSt);

            Student out;
            int cLin = 0, cBinIt = 0, cBinRec = 0, pCh = 0, pLp = 0, pDh = 0;
            bool fLin = LookupEngine::linearSearch(rawArr, n, target, out, cLin);
            LookupEngine::binarySearchIterative(sortedArr, n, target, out, cBinIt);
            LookupEngine::binarySearchRecursive(sortedArr, n, target, out, cBinRec);
            app.chainHT.search(target, out, &pCh);
            app.linearHT.search(target, out, &pLp);
            app.doubleHT.search(target, out, &pDh);

            if (fLin) {
                std::cout << "\n  Found: " << out.id << "  " << out.name
                          << " (CGPA " << std::fixed << std::setprecision(2) << out.cgpa << ")\n";
            } else {
                std::cout << "\n  ID " << target << " was not found.\n";
            }
            std::cout << "  Linear Search              : " << cLin << " comparisons\n"
                      << "  Binary Search (iterative)  : " << cBinIt << " comparisons\n"
                      << "  Binary Search (recursive)  : " << cBinRec << " comparisons\n"
                      << "  Separate Chaining          : " << pCh << " probe(s)\n"
                      << "  Linear Probing             : " << pLp << " probe(s)\n"
                      << "  Double Hashing (R=" << app.doubleHT.secondaryPrime() << ")      : "
                      << pDh << " probe(s)\n";

            delete[] rawArr;
            delete[] sortedArr;
        } else if (ch == 2) {
            Student* arr = nullptr;
            int n = 0;
            app.students.exportArray(arr, n);
            const int sizes[2] = {41, 73};

            std::cout << "\n  " << std::left << std::setw(10) << "Size M"
                      << std::setw(10) << "Load"
                      << std::setw(24) << "Method"
                      << std::right << std::setw(12) << "Collisions"
                      << std::setw(15) << "Total Probes"
                      << std::setw(12) << "Max Probe" << "\n";

            for (int t = 0; t < 2; ++t) {
                int M = sizes[t];
                ChainingHashTable chT(M);
                OpenAddressingHashTable lpT(M, PROBE_LINEAR);
                OpenAddressingHashTable dhT(M, PROBE_DOUBLE_HASH);
                for (int i = 0; i < n; ++i) {
                    chT.insert(arr[i]);
                    lpT.insert(arr[i]);
                    dhT.insert(arr[i]);
                }
                double alpha = static_cast<double>(n) / M;
                auto row = [&](const std::string& label, const HashMetrics& m) {
                    std::cout << "  " << std::left << std::setw(10) << M
                              << std::setw(10) << std::fixed << std::setprecision(2) << alpha
                              << std::setw(24) << label
                              << std::right << std::setw(12) << m.collisions
                              << std::setw(15) << m.totalInsertProbes
                              << std::setw(12) << m.maxProbeLength << "\n";
                };
                row("Separate Chaining", chT.getMetrics());
                row("Linear Probing", lpT.getMetrics());
                row("Double Hashing", dhT.getMetrics());
                if (t == 0) std::cout << "\n";
            }
            delete[] arr;
        }
    }
}

void menuCourseCatalog(AppContext& app) {
    while (true) {
        std::cout << "\nCourse Catalog (" << app.courseBst.size()
                  << " courses, BST height " << app.courseBst.height() << ")\n"
                  << "  1. List courses (Inorder)\n"
                  << "  2. Show Preorder, Postorder and Level-Order traversals\n"
                  << "  3. Search course by code\n"
                  << "  4. Add course\n"
                  << "  5. Delete course\n"
                  << "  6. Show Department / Program / Course hierarchy\n"
                  << "  0. Back\n";

        int ch = -1;
        if (!readInt("Choice: ", ch)) continue;
        if (ch == 0) break;

        if (ch == 1) {
            std::cout << "\n";
            app.courseBst.printInorder();
        } else if (ch == 2) {
            std::cout << "\n  Preorder:\n";
            app.courseBst.printPreorder();
            std::cout << "\n  Postorder:\n";
            app.courseBst.printPostorder();
            std::cout << "\n  Level-Order:\n";
            app.courseBst.printLevelOrder();
        } else if (ch == 3) {
            std::string code = readLineTrimmed("  Course code (e.g. CS-201): ");
            Course found;
            int comps = 0;
            if (app.courseBst.search(code, found, &comps)) {
                std::cout << "  Found in " << comps << " comparisons: "
                          << found.code << " - " << found.title << " (" << found.creditHours
                          << " cr), " << found.department << " / " << found.program << "\n";
            } else {
                std::cout << "  Course " << code << " not found (" << comps << " comparisons).\n";
            }
        } else if (ch == 4) {
            std::string code = readLineTrimmed("  Course code: ");
            std::string title = readLineTrimmed("  Title: ");
            int cr = 3;
            if (!readInt("  Credit hours (1-4): ", cr) || cr < 1 || cr > 6) cr = 3;
            std::string dept = readLineTrimmed("  Department: ");
            std::string prog = readLineTrimmed("  Program: ");
            if (code.empty() || title.empty()) continue;
            if (dept.empty()) dept = "Computer Science";
            if (prog.empty()) prog = "BS Computer Science";
            Course c(code, title, cr, dept, prog);
            if (app.courseBst.insert(c)) {
                app.hierarchy.registerCourse(c);
                std::cout << "  Added " << code << ".\n";
            } else {
                std::cout << "  Course " << code << " already exists.\n";
            }
        } else if (ch == 5) {
            std::string code = readLineTrimmed("  Course code to delete: ");
            if (app.courseBst.remove(code)) {
                app.hierarchy.unregisterCourse(code);
                std::cout << "  Deleted " << code << ".\n";
            } else {
                std::cout << "  Course " << code << " not found.\n";
            }
        } else if (ch == 6) {
            std::cout << "\n";
            app.hierarchy.printHierarchy();
        }
    }
}

void menuCampusMap(AppContext& app) {
    while (true) {
        std::cout << "\nCampus Map (" << app.campus.numBuildings()
                  << " buildings, " << app.campus.numWalkways()
                  << " walkways, " << app.campus.totalNetworkMetres() << " m total)\n"
                  << "  1. List buildings and walkways\n"
                  << "  2. Find route with fewest walkways (BFS)\n"
                  << "  3. Find shortest route by distance (Dijkstra vs BFS)\n"
                  << "  4. Check reachable buildings (DFS)\n"
                  << "  5. Minimum Spanning Tree (Kruskal and Prim)\n"
                  << "  6. Open or close a walkway\n"
                  << "  0. Back\n";

        int ch = -1;
        if (!readInt("Choice: ", ch)) continue;
        if (ch == 0) break;

        if (ch == 1) {
            std::cout << "\n";
            app.campus.printBuildings();
            std::cout << "\n  Adjacency List:\n";
            app.campus.printAdjacencySummary();
        } else if (ch == 2 || ch == 3) {
            std::cout << "\n";
            app.campus.printBuildings();
            int src = resolveBuildingInput(app.campus, "  From building (ID or code): ");
            int dst = resolveBuildingInput(app.campus, "  To building (ID or code): ");
            if (src < 0 || dst < 0) {
                std::cout << "  Invalid building ID or code.\n";
                continue;
            }
            std::cout << "\n";
            RouteResult bfsR;
            app.campus.bfsFewestWalkways(src, dst, bfsR);
            if (ch == 2) {
                app.campus.printRoute("BFS (Fewest Walkways)", bfsR);
            } else {
                RouteResult dijR;
                app.campus.dijkstraShortest(src, dst, dijR);
                app.campus.printRoute("Dijkstra (Shortest Distance)", dijR);
                app.campus.printRoute("BFS (Fewest Walkways)", bfsR);
                if (dijR.found && bfsR.found && dijR.totalMetres < bfsR.totalMetres) {
                    std::cout << "  Dijkstra saves " << (bfsR.totalMetres - dijR.totalMetres)
                              << " m compared to BFS.\n";
                }
            }
        } else if (ch == 4) {
            int src = resolveBuildingInput(app.campus, "  Start building (ID or code): ");
            if (src < 0) {
                std::cout << "  Invalid building.\n";
                continue;
            }
            ReachabilityResult reach;
            app.campus.dfsReachability(src, reach);
            std::cout << "  DFS from " << app.campus.buildingLabel(src) << " reached "
                      << reach.visitedCount << " of " << reach.totalVertices << " buildings:\n    ";
            for (int i = 0; i < reach.visitedCount; ++i) {
                if (i > 0) std::cout << " -> ";
                if (i > 0 && i % 8 == 0) std::cout << "\n    ";
                std::cout << app.campus.buildingCode(reach.visitedOrder[i]);
            }
            std::cout << "\n";
        } else if (ch == 5) {
            std::cout << "\n";
            MSTResult kr, pr;
            app.campus.kruskalMST(kr);
            app.campus.primMST(pr, 0);
            app.campus.printMST("Kruskal", kr);
            std::cout << "  Prim MST total check: " << pr.mstMetres << " m across "
                      << pr.edgeCount << " walkways.\n";
        } else if (ch == 6) {
            int u = resolveBuildingInput(app.campus, "  First building (ID or code): ");
            int v = resolveBuildingInput(app.campus, "  Second building (ID or code): ");
            int state = 1;
            if (u < 0 || v < 0 || !readInt("  Status (0 = closed, 1 = open): ", state)) continue;
            if (app.campus.setWalkwayActive(u, v, state != 0)) {
                std::cout << "  Walkway " << app.campus.buildingCode(u) << " <-> "
                          << app.campus.buildingCode(v) << " set to "
                          << (state != 0 ? "open" : "closed") << ".\n";
            } else {
                std::cout << "  Walkway not found.\n";
            }
        }
    }
}

void menuNoticeCompression(AppContext& app) {
    while (true) {
        std::cout << "\nNotice Compression (Huffman Coding)\n"
                  << "  1. Compress Registrar Exam Notice (682 chars)\n"
                  << "  2. Compress Fiber Maintenance Notice (550 chars)\n"
                  << "  3. Enter custom text to compress\n"
                  << "  0. Back\n";

        int ch = -1;
        if (!readInt("Choice: ", ch)) continue;
        if (ch == 0) break;

        std::string text;
        if (ch == 1) {
            text = SeedData::defaultRegistrarNotice();
        } else if (ch == 2) {
            text = SeedData::secondaryMaintenanceNotice();
        } else if (ch == 3) {
            text = readLineTrimmed("  Enter notice text: ");
            if (text.empty()) continue;
        } else {
            continue;
        }

        std::cout << "\n  Text preview: "
                  << text.substr(0, 120) << (text.size() > 120 ? "..." : "") << "\n\n";

        CompressionStats st = app.huffman.compressAndVerify(text);
        app.huffman.printSummary(st);
        std::cout << "\n  First 80 encoded bits:\n    "
                  << st.encodedBits.substr(0, 80)
                  << (st.encodedBits.size() > 80 ? "..." : "") << "\n\n";
        app.huffman.printCodeTable(10);
    }
}

} // namespace

int main(int argc, char* argv[]) {
    AppContext app;

    if (argc > 1) {
        std::string flag = argv[1];
        if (flag == "--test") {
            bool ok = Evaluator::runAllAdtTests(true);
            return ok ? 0 : 1;
        }
        if (flag == "--eval") {
            Evaluator::runSection8Benchmarks();
            return 0;
        }
        if (flag == "--all") {
            bool ok = Evaluator::runAllAdtTests(true);
            Evaluator::runSection8Benchmarks();
            return ok ? 0 : 1;
        }
    }

    std::cout << "Smart Campus Assistant\n";

    while (true) {
        std::cout << "\nMain Menu (Students: " << app.students.size()
                  << ", Undo: " << app.history.undoCount()
                  << ", Desk Queue: " << app.desk.pendingCount()
                  << ", Courses: " << app.courseBst.size()
                  << ", Buildings: " << app.campus.numBuildings() << ")\n"
                  << "  1. Student Records\n"
                  << "  2. Undo/Redo and Service Desk\n"
                  << "  3. Fast Student Lookup\n"
                  << "  4. Course Catalog\n"
                  << "  5. Campus Map\n"
                  << "  6. Notice Compression\n"
                  << "  7. Run ADT Tests and Benchmarks\n"
                  << "  0. Exit\n";

        int choice = -1;
        if (!readInt("Choice: ", choice)) {
            if (std::cin.eof()) break;
            std::cout << "  Please enter a number from 0 to 7.\n";
            continue;
        }

        switch (choice) {
            case 1: menuStudentRecords(app); break;
            case 2: menuUndoAndServiceDesk(app); break;
            case 3: menuFastLookup(app); break;
            case 4: menuCourseCatalog(app); break;
            case 5: menuCampusMap(app); break;
            case 6: menuNoticeCompression(app); break;
            case 7:
                Evaluator::runAllAdtTests(true);
                Evaluator::runSection8Benchmarks();
                break;
            case 0:
                std::cout << "Goodbye.\n";
                return 0;
            default:
                std::cout << "  Invalid option.\n";
                break;
        }
    }
    return 0;
}
