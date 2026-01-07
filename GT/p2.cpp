#include <bits/stdc++.h>
using namespace std;

/*
 Graph representation:
 vertex -> list of (connected_vertex, edge_label)
 Supports MULTIGRAPH
*/
using Graph = map<int, vector<pair<int,char>>>;
using VertexSet = set<int>;

/* Print Graph */
void printGraph(const Graph& g) {
    for (auto &u : g) {
        cout << u.first << " -> ";
        for (auto &v : u.second) {
            cout << "(" << v.first << ", " << v.second << ") ";
        }
        cout << endl;
    }
}

/* Input Graph */
Graph inputGraph(VertexSet &vertices) {
    Graph g;
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter vertex labels:\n";
    for (int i = 0; i < V; i++) {
        int x;
        cin >> x;
        vertices.insert(x);
        g[x]; // initialize vertex
    }

    cout << "Enter number of edges: ";
    cin >> E;
    cout << "Enter edges (u v label):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        char lbl;
        cin >> u >> v >> lbl;
        g[u].push_back({v, lbl});
        g[v].push_back({u, lbl}); // undirected
    }

    return g;
}

/* Get all edges between two vertices */
vector<char> getAllEdges(const Graph& g, int u, int v) {
    vector<char> res;
    if (!g.count(u)) return res;
    for (auto &p : g.at(u)) {
        if (p.first == v)
            res.push_back(p.second);
    }
    return res;
}

/* UNION */
Graph unionGraph(const Graph& g1, const Graph& g2, const VertexSet& V) {
    Graph res;
    for (int u : V) res[u];

    for (int u : V) {
        for (int v : V) {
            if (u < v) {
                for (char e : getAllEdges(g1, u, v)) {
                    res[u].push_back({v, e});
                    res[v].push_back({u, e});
                }
                for (char e : getAllEdges(g2, u, v)) {
                    res[u].push_back({v, e});
                    res[v].push_back({u, e});
                }
            }
        }
    }
    return res;
}

/* INTERSECTION */
Graph intersectionGraph(const Graph& g1, const Graph& g2, const VertexSet& V) {
    Graph res;
    for (int u : V) res[u];

    for (int u : V) {
        for (int v : V) {
            if (u < v) {
                auto e1 = getAllEdges(g1, u, v);
                auto e2 = getAllEdges(g2, u, v);
                for (char x : e1) {
                    if (find(e2.begin(), e2.end(), x) != e2.end()) {
                        res[u].push_back({v, x});
                        res[v].push_back({u, x});
                    }
                }
            }
        }
    }
    return res;
}

/* DIFFERENCE (G1 - G2) */
Graph differenceGraph(const Graph& g1, const Graph& g2, const VertexSet& V) {
    Graph res;
    for (int u : V) res[u];

    for (int u : V) {
        for (int v : V) {
            if (u < v) {
                auto e1 = getAllEdges(g1, u, v);
                auto e2 = getAllEdges(g2, u, v);
                for (char x : e1) {
                    if (find(e2.begin(), e2.end(), x) == e2.end()) {
                        res[u].push_back({v, x});
                        res[v].push_back({u, x});
                    }
                }
            }
        }
    }
    return res;
}

/* RING SUM (SYMMETRIC DIFFERENCE) */
Graph ringSumGraph(const Graph& g1, const Graph& g2, const VertexSet& V) {
    Graph d1 = differenceGraph(g1, g2, V);
    Graph d2 = differenceGraph(g2, g1, V);
    return unionGraph(d1, d2, V);
}

/* COMPLEMENT (on union vertex set) */
Graph complementGraph(const Graph& g, const VertexSet& V) {
    Graph res;
    for (int u : V) res[u];

    for (int u : V) {
        for (int v : V) {
            if (u < v && getAllEdges(g, u, v).empty()) {
                res[u].push_back({v, '1'});
                res[v].push_back({u, '1'});
            }
        }
    }
    return res;
}

/* MAIN */
int main() {
    Graph g1, g2;
    VertexSet V1, V2, V;

    cout << "\nINPUT GRAPH 1 ---\n";
    g1 = inputGraph(V1);

    cout << "\nINPUT GRAPH 2 ---\n";
    g2 = inputGraph(V2);

    V = V1;
    V.insert(V2.begin(), V2.end());

    int choice;
    do {
        cout << "\nGraph Operations Menu\n";
        cout << "1. Union\n";
        cout << "2. Intersection\n";
        cout << "3. Difference (G1 - G2)\n";
        cout << "4. Ring Sum\n";
        cout << "5. Complement of G1\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        Graph res;
        switch (choice) {
            case 1:
                res = unionGraph(g1, g2, V);
                cout << "\nUnion Graph:\n";
                printGraph(res);
                break;

            case 2:
                res = intersectionGraph(g1, g2, V);
                cout << "\nIntersection Graph:\n";
                printGraph(res);
                break;

            case 3:
                res = differenceGraph(g1, g2, V);
                cout << "\nDifference (G1 - G2):\n";
                printGraph(res);
                break;

            case 4:
                res = ringSumGraph(g1, g2, V);
                cout << "\nRing Sum Graph:\n";
                printGraph(res);
                break;

            case 5:
                res = complementGraph(g1, V);
                cout << "\nComplement of Graph 1:\n";
                printGraph(res);
                break;

            case 6:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
