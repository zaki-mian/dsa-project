#ifndef CAMPUS_GRAPH_H
#define CAMPUS_GRAPH_H

#include <string>

/*
 * Module M5: CampusGraph (Weighted undirected adjacency-list graph) &
 *            DisjointSet (Union-Find ADT for Kruskal's MST)
 *
 * DisjointSet Operations:
 *   find(x)            - Finds representative with path compression. Time: O(alpha(V))
 *   unite(a, b)        - Merges sets by rank; false if same set.     Time: O(alpha(V))
 *
 * CampusGraph Operations:
 *   addBuilding(code, name)            - Registers vertex.           Time: O(1) amortized
 *   addWalkway(u, v, metres)           - Adds undirected edge.       Time: O(deg(u))
 *   setWalkwayActive(u, v, active)     - Toggles edge for closures.  Time: O(deg(u) + deg(v))
 *   bfsFewestWalkways(src, dst, res)   - Unweighted shortest hops.   Time: O(V + E)
 *   dfsReachability(src, res)          - Connected reachability.     Time: O(V + E)
 *   dijkstraShortest(src, dst, res)    - Weighted shortest distance. Time: O((V + E) log V)
 *   kruskalMST(res)                    - Minimum spanning tree.      Time: O(E log E)
 *   primMST(res, start)                - Minimum spanning tree.      Time: O((V + E) log V)
 */

class DisjointSet {
private:
    int* parent;
    int* rankArr;
    int n;

    DisjointSet(const DisjointSet&) = delete;
    DisjointSet& operator=(const DisjointSet&) = delete;

public:
    explicit DisjointSet(int count);
    ~DisjointSet();

    int find(int x);
    bool unite(int a, int b);
};

struct WalkwayEdge {
    int u;
    int v;
    int metres;
    bool active;

    WalkwayEdge() : u(0), v(0), metres(0), active(true) {}
    WalkwayEdge(int u_, int v_, int m_, bool act_ = true)
        : u(u_), v(v_), metres(m_), active(act_) {}
};

struct RouteResult {
    bool found;
    int hopCount;
    int totalMetres;
    int pathNodes[64];
    int pathLength;

    RouteResult() : found(false), hopCount(0), totalMetres(0), pathLength(0) {}
};

struct ReachabilityResult {
    int startVertex;
    int visitedOrder[64];
    int visitedCount;
    int totalVertices;

    ReachabilityResult() : startVertex(0), visitedCount(0), totalVertices(0) {}
};

struct MSTResult {
    bool connected;
    WalkwayEdge selected[64];
    int edgeCount;
    int mstMetres;
    int allWalkwaysMetres;

    MSTResult() : connected(false), edgeCount(0), mstMetres(0), allWalkwaysMetres(0) {}
};

class CampusGraph {
private:
    struct AdjNode {
        int to;
        int metres;
        bool active;
        AdjNode* next;
        AdjNode(int t, int m, AdjNode* nxt) : to(t), metres(m), active(true), next(nxt) {}
    };

    struct Building {
        int id;
        std::string code;
        std::string name;
        AdjNode* head;
        Building() : id(0), code(""), name(""), head(nullptr) {}
    };

    Building* buildings;
    int buildingCap;
    int buildingCount;

    WalkwayEdge* walkways;
    int walkwayCap;
    int walkwayCount;

    CampusGraph(const CampusGraph&) = delete;
    CampusGraph& operator=(const CampusGraph&) = delete;

    void growBuildings();
    void growWalkways();
    void dfsRec(int u, bool* visited, ReachabilityResult& res) const;
    int edgeWeightBetween(int u, int v) const;

public:
    CampusGraph(int initialBuildingCap = 24, int initialWalkwayCap = 48);
    ~CampusGraph();

    int addBuilding(const std::string& code, const std::string& name);
    bool addWalkway(int u, int v, int metres);
    bool setWalkwayActive(int u, int v, bool active);

    int findBuildingByCode(const std::string& code) const;
    int numBuildings() const { return buildingCount; }
    int numWalkways() const { return walkwayCount; }
    int totalNetworkMetres() const;

    std::string buildingCode(int id) const;
    std::string buildingName(int id) const;
    std::string buildingLabel(int id) const;

    bool bfsFewestWalkways(int src, int dst, RouteResult& out) const;
    bool dfsReachability(int src, ReachabilityResult& out) const;
    bool dijkstraShortest(int src, int dst, RouteResult& out) const;
    bool kruskalMST(MSTResult& out) const;
    bool primMST(MSTResult& out, int startVertex = 0) const;

    void printBuildings() const;
    void printAdjacencySummary() const;
    void printRoute(const std::string& label, const RouteResult& r) const;
    void printMST(const std::string& methodLabel, const MSTResult& mst) const;
};

#endif
