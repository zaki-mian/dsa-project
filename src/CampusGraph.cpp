#include "../include/CampusGraph.h"
#include "../include/Queue.h"
#include "../include/MinHeap.h"
#include "../include/StudentList.h"
#include <iostream>
#include <iomanip>
#include <climits>

// DisjointSet implementation

DisjointSet::DisjointSet(int count) : parent(nullptr), rankArr(nullptr), n(count) {
    parent = new int[n];
    rankArr = new int[n];
    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        rankArr[i] = 0;
    }
}

DisjointSet::~DisjointSet() {
    delete[] parent;
    delete[] rankArr;
}

int DisjointSet::find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

bool DisjointSet::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra == rb) return false;
    if (rankArr[ra] < rankArr[rb]) {
        parent[ra] = rb;
    } else if (rankArr[ra] > rankArr[rb]) {
        parent[rb] = ra;
    } else {
        parent[rb] = ra;
        ++rankArr[ra];
    }
    return true;
}

// CampusGraph implementation

namespace {

struct DijkstraNode {
    int vertex;
    int dist;
};

struct DijkstraLess {
    bool operator()(const DijkstraNode& a, const DijkstraNode& b) const {
        if (a.dist != b.dist) return a.dist < b.dist;
        return a.vertex < b.vertex;
    }
};

struct PrimCandidate {
    int from;
    int to;
    int metres;
};

struct PrimLess {
    bool operator()(const PrimCandidate& a, const PrimCandidate& b) const {
        if (a.metres != b.metres) return a.metres < b.metres;
        if (a.from != b.from) return a.from < b.from;
        return a.to < b.to;
    }
};

struct EdgeWeightLess {
    bool operator()(const WalkwayEdge& a, const WalkwayEdge& b) const {
        if (a.metres != b.metres) return a.metres < b.metres;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    }
};

char upperChar(char c) {
    if (c >= 'a' && c <= 'z') return static_cast<char>(c - 'a' + 'A');
    return c;
}

std::string toUpperStr(const std::string& s) {
    std::string out = s;
    for (size_t i = 0; i < out.size(); ++i) out[i] = upperChar(out[i]);
    return out;
}

} // namespace

CampusGraph::CampusGraph(int initialBuildingCap, int initialWalkwayCap)
    : buildings(nullptr),
      buildingCap(initialBuildingCap < 8 ? 8 : initialBuildingCap),
      buildingCount(0),
      walkways(nullptr),
      walkwayCap(initialWalkwayCap < 16 ? 16 : initialWalkwayCap),
      walkwayCount(0) {
    buildings = new Building[buildingCap];
    walkways = new WalkwayEdge[walkwayCap];
}

CampusGraph::~CampusGraph() {
    for (int i = 0; i < buildingCount; ++i) {
        AdjNode* curr = buildings[i].head;
        while (curr) {
            AdjNode* victim = curr;
            curr = curr->next;
            delete victim;
        }
    }
    delete[] buildings;
    delete[] walkways;
}

void CampusGraph::growBuildings() {
    int nextCap = buildingCap * 2;
    Building* next = new Building[nextCap];
    for (int i = 0; i < buildingCount; ++i) next[i] = buildings[i];
    delete[] buildings;
    buildings = next;
    buildingCap = nextCap;
}

void CampusGraph::growWalkways() {
    int nextCap = walkwayCap * 2;
    WalkwayEdge* next = new WalkwayEdge[nextCap];
    for (int i = 0; i < walkwayCount; ++i) next[i] = walkways[i];
    delete[] walkways;
    walkways = next;
    walkwayCap = nextCap;
}

int CampusGraph::addBuilding(const std::string& code, const std::string& name) {
    if (buildingCount == buildingCap) growBuildings();
    int id = buildingCount++;
    buildings[id].id = id;
    buildings[id].code = code;
    buildings[id].name = name;
    buildings[id].head = nullptr;
    return id;
}

bool CampusGraph::addWalkway(int u, int v, int metres) {
    if (u < 0 || u >= buildingCount || v < 0 || v >= buildingCount || u == v || metres <= 0) {
        return false;
    }
    for (AdjNode* curr = buildings[u].head; curr != nullptr; curr = curr->next) {
        if (curr->to == v) return false; // Avoid parallel duplicate walkway
    }

    buildings[u].head = new AdjNode(v, metres, buildings[u].head);
    buildings[v].head = new AdjNode(u, metres, buildings[v].head);

    if (walkwayCount == walkwayCap) growWalkways();
    int a = (u < v) ? u : v;
    int b = (u < v) ? v : u;
    walkways[walkwayCount++] = WalkwayEdge(a, b, metres, true);
    return true;
}

bool CampusGraph::setWalkwayActive(int u, int v, bool active) {
    if (u < 0 || u >= buildingCount || v < 0 || v >= buildingCount) return false;
    bool found = false;
    for (AdjNode* c = buildings[u].head; c; c = c->next) {
        if (c->to == v) { c->active = active; found = true; }
    }
    for (AdjNode* c = buildings[v].head; c; c = c->next) {
        if (c->to == u) { c->active = active; found = true; }
    }
    for (int i = 0; i < walkwayCount; ++i) {
        if ((walkways[i].u == u && walkways[i].v == v) ||
            (walkways[i].u == v && walkways[i].v == u)) {
            walkways[i].active = active;
        }
    }
    return found;
}

int CampusGraph::findBuildingByCode(const std::string& code) const {
    std::string target = toUpperStr(code);
    for (int i = 0; i < buildingCount; ++i) {
        if (toUpperStr(buildings[i].code) == target) return i;
    }
    return -1;
}

int CampusGraph::totalNetworkMetres() const {
    int sum = 0;
    for (int i = 0; i < walkwayCount; ++i) {
        if (walkways[i].active) sum += walkways[i].metres;
    }
    return sum;
}

std::string CampusGraph::buildingCode(int id) const {
    if (id < 0 || id >= buildingCount) return "?";
    return buildings[id].code;
}

std::string CampusGraph::buildingName(int id) const {
    if (id < 0 || id >= buildingCount) return "Unknown";
    return buildings[id].name;
}

std::string CampusGraph::buildingLabel(int id) const {
    if (id < 0 || id >= buildingCount) return "?";
    return buildings[id].code + " (" + buildings[id].name + ")";
}

int CampusGraph::edgeWeightBetween(int u, int v) const {
    for (AdjNode* c = buildings[u].head; c; c = c->next) {
        if (c->to == v && c->active) return c->metres;
    }
    return 0;
}

bool CampusGraph::bfsFewestWalkways(int src, int dst, RouteResult& out) const {
    out = RouteResult();
    if (src < 0 || src >= buildingCount || dst < 0 || dst >= buildingCount) return false;

    bool* visited = new bool[buildingCount];
    int* parent = new int[buildingCount];
    for (int i = 0; i < buildingCount; ++i) {
        visited[i] = false;
        parent[i] = -1;
    }

    Queue<int> q;
    visited[src] = true;
    q.enqueue(src);

    while (!q.isEmpty()) {
        int u = -1;
        q.dequeue(u);
        if (u == dst) break;

        for (AdjNode* e = buildings[u].head; e != nullptr; e = e->next) {
            if (!e->active) continue;
            if (!visited[e->to]) {
                visited[e->to] = true;
                parent[e->to] = u;
                q.enqueue(e->to);
            }
        }
    }

    if (!visited[dst]) {
        delete[] visited;
        delete[] parent;
        return false;
    }

    int rev[64];
    int len = 0;
    for (int cur = dst; cur != -1 && len < 64; cur = parent[cur]) {
        rev[len++] = cur;
    }
    for (int i = 0; i < len; ++i) {
        out.pathNodes[i] = rev[len - 1 - i];
    }
    out.pathLength = len;
    out.hopCount = len - 1;
    out.totalMetres = 0;
    for (int i = 0; i + 1 < len; ++i) {
        out.totalMetres += edgeWeightBetween(out.pathNodes[i], out.pathNodes[i + 1]);
    }
    out.found = true;

    delete[] visited;
    delete[] parent;
    return true;
}

void CampusGraph::dfsRec(int u, bool* visited, ReachabilityResult& res) const {
    visited[u] = true;
    if (res.visitedCount < 64) {
        res.visitedOrder[res.visitedCount++] = u;
    }
    for (AdjNode* e = buildings[u].head; e != nullptr; e = e->next) {
        if (e->active && !visited[e->to]) {
            dfsRec(e->to, visited, res);
        }
    }
}

bool CampusGraph::dfsReachability(int src, ReachabilityResult& out) const {
    out = ReachabilityResult();
    if (src < 0 || src >= buildingCount) return false;

    out.startVertex = src;
    out.totalVertices = buildingCount;
    bool* visited = new bool[buildingCount];
    for (int i = 0; i < buildingCount; ++i) visited[i] = false;

    dfsRec(src, visited, out);

    delete[] visited;
    return true;
}

bool CampusGraph::dijkstraShortest(int src, int dst, RouteResult& out) const {
    out = RouteResult();
    if (src < 0 || src >= buildingCount || dst < 0 || dst >= buildingCount) return false;

    int* dist = new int[buildingCount];
    int* parent = new int[buildingCount];
    bool* settled = new bool[buildingCount];

    for (int i = 0; i < buildingCount; ++i) {
        dist[i] = INT_MAX;
        parent[i] = -1;
        settled[i] = false;
    }

    MinHeap<DijkstraNode, DijkstraLess> pq(buildingCount * 2);
    dist[src] = 0;
    pq.insert({src, 0});

    while (!pq.isEmpty()) {
        DijkstraNode top;
        pq.extractMin(top);
        int u = top.vertex;

        if (settled[u]) continue;
        settled[u] = true;
        if (u == dst) break;

        for (AdjNode* e = buildings[u].head; e != nullptr; e = e->next) {
            if (!e->active) continue;
            if (!settled[e->to] && dist[u] != INT_MAX && dist[u] + e->metres < dist[e->to]) {
                dist[e->to] = dist[u] + e->metres;
                parent[e->to] = u;
                pq.insert({e->to, dist[e->to]});
            }
        }
    }

    if (dist[dst] == INT_MAX) {
        delete[] dist;
        delete[] parent;
        delete[] settled;
        return false;
    }

    int rev[64];
    int len = 0;
    for (int cur = dst; cur != -1 && len < 64; cur = parent[cur]) {
        rev[len++] = cur;
    }
    for (int i = 0; i < len; ++i) {
        out.pathNodes[i] = rev[len - 1 - i];
    }
    out.pathLength = len;
    out.hopCount = len - 1;
    out.totalMetres = dist[dst];
    out.found = true;

    delete[] dist;
    delete[] parent;
    delete[] settled;
    return true;
}

bool CampusGraph::kruskalMST(MSTResult& out) const {
    out = MSTResult();
    if (buildingCount == 0) return false;

    WalkwayEdge* sortedEdges = new WalkwayEdge[walkwayCount];
    int activeEdges = 0;
    for (int i = 0; i < walkwayCount; ++i) {
        if (walkways[i].active) {
            sortedEdges[activeEdges++] = walkways[i];
            out.allWalkwaysMetres += walkways[i].metres;
        }
    }

    SortStats dummy;
    Sorter<WalkwayEdge, EdgeWeightLess>::run(sortedEdges, activeEdges, ALG_MERGE, EdgeWeightLess(), dummy);

    DisjointSet dsu(buildingCount);
    for (int i = 0; i < activeEdges && out.edgeCount < buildingCount - 1; ++i) {
        if (dsu.unite(sortedEdges[i].u, sortedEdges[i].v)) {
            out.selected[out.edgeCount++] = sortedEdges[i];
            out.mstMetres += sortedEdges[i].metres;
        }
    }

    delete[] sortedEdges;
    out.connected = (out.edgeCount == buildingCount - 1);
    return out.connected;
}

bool CampusGraph::primMST(MSTResult& out, int startVertex) const {
    out = MSTResult();
    if (buildingCount == 0 || startVertex < 0 || startVertex >= buildingCount) return false;
    out.allWalkwaysMetres = totalNetworkMetres();

    bool* inTree = new bool[buildingCount];
    for (int i = 0; i < buildingCount; ++i) inTree[i] = false;

    MinHeap<PrimCandidate, PrimLess> pq(walkwayCount * 2 + 4);
    inTree[startVertex] = true;
    int visitedCount = 1;

    for (AdjNode* e = buildings[startVertex].head; e != nullptr; e = e->next) {
        if (e->active) pq.insert({startVertex, e->to, e->metres});
    }

    while (!pq.isEmpty() && out.edgeCount < buildingCount - 1) {
        PrimCandidate cand;
        pq.extractMin(cand);
        if (inTree[cand.to]) continue;

        inTree[cand.to] = true;
        ++visitedCount;
        out.selected[out.edgeCount++] = WalkwayEdge(cand.from, cand.to, cand.metres, true);
        out.mstMetres += cand.metres;

        for (AdjNode* e = buildings[cand.to].head; e != nullptr; e = e->next) {
            if (e->active && !inTree[e->to]) {
                pq.insert({cand.to, e->to, e->metres});
            }
        }
    }

    delete[] inTree;
    out.connected = (visitedCount == buildingCount);
    return out.connected;
}

void CampusGraph::printBuildings() const {
    std::cout << "  " << std::left << std::setw(5) << "ID"
              << std::setw(9) << "Code"
              << std::setw(30) << "Building Name"
              << "Connected Walkways\n";
    for (int i = 0; i < buildingCount; ++i) {
        int deg = 0;
        for (AdjNode* e = buildings[i].head; e; e = e->next) {
            if (e->active) ++deg;
        }
        std::cout << "  " << std::left << std::setw(5) << i
                  << std::setw(9) << buildings[i].code
                  << std::setw(30) << buildings[i].name
                  << deg << "\n";
    }
}

void CampusGraph::printAdjacencySummary() const {
    for (int i = 0; i < buildingCount; ++i) {
        std::cout << "  [" << std::setw(2) << i << "] "
                  << std::left << std::setw(7) << buildings[i].code << ": ";
        bool first = true;
        for (AdjNode* e = buildings[i].head; e; e = e->next) {
            if (!first) std::cout << ", ";
            std::cout << buildings[e->to].code << "(" << e->metres << "m"
                      << (e->active ? "" : ",closed") << ")";
            first = false;
        }
        std::cout << "\n";
    }
}

void CampusGraph::printRoute(const std::string& label, const RouteResult& r) const {
    std::cout << "  " << label << ":\n";
    if (!r.found) {
        std::cout << "    No active route connects the selected buildings.\n";
        return;
    }
    std::cout << "    Path : ";
    for (int i = 0; i < r.pathLength; ++i) {
        if (i > 0) {
            int seg = edgeWeightBetween(r.pathNodes[i - 1], r.pathNodes[i]);
            std::cout << " -> " << buildings[r.pathNodes[i]].code << " (" << seg << "m)";
        } else {
            std::cout << buildings[r.pathNodes[i]].code;
        }
    }
    std::cout << "\n    Total: " << r.hopCount << " walkway(s), "
              << r.totalMetres << " m\n";
}

void CampusGraph::printMST(const std::string& methodLabel, const MSTResult& mst) const {
    std::cout << "  Minimum Spanning Tree (" << methodLabel << "):\n";
    if (!mst.connected) {
        std::cout << "    Campus graph is currently disconnected; spanning tree incomplete.\n";
        return;
    }
    std::cout << "  " << std::left << std::setw(5) << "No."
              << std::setw(33) << "From Building"
              << std::setw(33) << "To Building"
              << std::right << std::setw(10) << "Distance" << "\n";
    for (int i = 0; i < mst.edgeCount; ++i) {
        const WalkwayEdge& e = mst.selected[i];
        std::cout << "  " << std::left << std::setw(5) << (i + 1)
                  << std::setw(33) << buildingLabel(e.u)
                  << std::setw(33) << buildingLabel(e.v)
                  << std::right << std::setw(8) << e.metres << " m\n";
    }
    int saved = mst.allWalkwaysMetres - mst.mstMetres;
    double pct = (mst.allWalkwaysMetres > 0)
                     ? (100.0 * saved / mst.allWalkwaysMetres)
                     : 0.0;
    std::cout << "  Selected walkways : " << mst.edgeCount << " (connects all "
              << buildingCount << " buildings)\n";
    std::cout << "  MST total length  : " << mst.mstMetres << " m (out of "
              << mst.allWalkwaysMetres << " m total walkways, saves "
              << saved << " m / " << std::fixed << std::setprecision(1) << pct << "%)\n";
}
