#include <bits/stdc++.h>
using namespace std;

// Graph: vertex -> list of (vertex, weight)
using Graph = map<char, vector<pair<char, int>>>;
using VertexSet = set<char>;

// ================= PRINT GRAPH =================
void printGraph(const Graph &g)
{
    if (g.empty())
    {
        cout << "Graph is empty\n";
        return;
    }
    for (auto &it : g)
    {
        cout << it.first << " -> ";
        if (it.second.empty())
            cout << "(no edges)";
        for (auto &p : it.second)
            cout << "(" << p.first << "," << p.second << ") ";
        cout << "\n";
    }\
}

// ================= INPUT GRAPH =================
Graph inputGraph(VertexSet &V)
{
    Graph g;
    int n, m;

    cout << "Number of vertices: ";
    cin >> n;

    cout << "Vertex labels: ";
    for (int i = 0; i < n; i++)
    {
        char x;
        cin >> x;
        V.insert(x);
        g[x];
    }

    cout << "Number of edges: ";
    cin >> m;

    cout << "Edges (u v weight):\n";
    for (int i = 0; i < m; i++)
    {
        char u, v;
        int w;
        cin >> u >> v >> w;

        if (V.count(u) && V.count(v))
        {
            g[u].push_back({v, w});
            if (u != v)
                g[v].push_back({u, w});
        }
    }
    return g;
}

// ================= HELPER FUNCTIONS =================
bool hasEdge(const Graph &g, char u, char v)
{
    if (!g.count(u))
        return false;
    for (auto &p : g.at(u))
        if (p.first == v)
            return true;
    return false;
}

vector<int> getEdges(const Graph &g, char u, char v)
{
    vector<int> r;
    if (!g.count(u))
        return r;
    for (auto &p : g.at(u))
        if (p.first == v)
            r.push_back(p.second);
    return r;
}

bool edgeExists(const Graph &g, char u, char v, int w)
{
    if (!g.count(u))
        return false;
    for (auto &p : g.at(u))
        if (p.first == v && p.second == w)
            return true;
    return false;
}

// ================= COMPLEMENT =================
Graph complementGraph(const Graph &g, const VertexSet &V)
{
    Graph r;
    for (char u : V)
        r[u];

    for (char u : V)
    {
        for (char v : V)
        {
            if (u <= v && !hasEdge(g, u, v))
            {
                r[u].push_back({v, 1});
                if (u != v)
                    r[v].push_back({u, 1});
            }
        }
    }
    return r;
}

// ================= UNION =================
Graph unionGraph(const Graph &g1, const Graph &g2, const VertexSet &V1, const VertexSet &V2)
{
    Graph r;
    VertexSet all = V1;
    all.insert(V2.begin(), V2.end());

    for (char u : all)
        r[u];

    for (char u : all)
    {
        for (char v : all)
        {
            if (u <= v)
            {
                for (int w : getEdges(g1, u, v))
                {
                    r[u].push_back({v, w});
                    if (u != v)
                        r[v].push_back({u, w});
                }
                for (int w : getEdges(g2, u, v))
                {
                    r[u].push_back({v, w});
                    if (u != v)
                        r[v].push_back({u, w});
                }
            }
        }
    }
    return r;
}

// ================= INTERSECTION =================
Graph intersectionGraph(const Graph &g1, const Graph &g2, const VertexSet &V1, const VertexSet &V2)
{
    Graph r;
    for (char u : V1)
        if (V2.count(u))
            r[u];

    for (auto &a : r)
    {
        for (auto &b : r)
        {
            char u = a.first, v = b.first;
            if (u <= v)
            {
                auto e1 = getEdges(g1, u, v);
                auto e2 = getEdges(g2, u, v);
                for (int w : e1)
                    if (find(e2.begin(), e2.end(), w) != e2.end())
                    {
                        r[u].push_back({v, w});
                        if (u != v)
                            r[v].push_back({u, w});
                    }
            }
        }
    }
    return r;
}

// ================= DIFFERENCE =================
Graph differenceGraph(const Graph &g1, const Graph &g2, const VertexSet &V1)
{
    Graph r;
    for (char u : V1)
        r[u];

    for (char u : V1)
    {
        for (char v : V1)
        {
            if (u <= v)
            {
                auto e1 = getEdges(g1, u, v);
                auto e2 = getEdges(g2, u, v);
                for (int w : e1)
                    if (find(e2.begin(), e2.end(), w) == e2.end())
                    {
                        r[u].push_back({v, w});
                        if (u != v)
                            r[v].push_back({u, w});
                    }
            }
        }
    }
    return r;
}

// ================= RING SUM =================
Graph ringSumGraph(const Graph &g1, const Graph &g2, const VertexSet &V1, const VertexSet &V2)
{
    Graph r;
    VertexSet all = V1;
    all.insert(V2.begin(), V2.end());

    for (char u : all)
        r[u];

    for (char u : all)
    {
        for (char v : all)
        {
            if (u <= v)
            {
                auto e1 = getEdges(g1, u, v);
                auto e2 = getEdges(g2, u, v);

                for (int w : e1)
                    if (find(e2.begin(), e2.end(), w) == e2.end())
                    {
                        r[u].push_back({v, w});
                        if (u != v)
                            r[v].push_back({u, w});
                    }

                for (int w : e2)
                    if (find(e1.begin(), e1.end(), w) == e1.end())
                    {
                        r[u].push_back({v, w});
                        if (u != v)
                            r[v].push_back({u, w});
                    }
            }
        }
    }
    return r;
}

// ================= CORRECT FUSION =================
void fusion(Graph &g, VertexSet &V, char v1, char v2)
{
    if (!V.count(v1) || !V.count(v2) || v1 == v2)
        return;

    for (auto &p : g[v2])
    {
        char nei = p.first;
        int w = p.second;

        char newNeighbor = (nei == v1 || nei == v2) ? v1 : nei;

        if (!edgeExists(g, v1, newNeighbor, w))
            g[v1].push_back({newNeighbor, w});

        if (g.count(nei))
        {
            for (auto &x : g[nei])
                if (x.first == v2)
                    x.first = v1;
        }
    }

    // Remove duplicate edges
    set<pair<char, int>> unique(g[v1].begin(), g[v1].end());
    g[v1].assign(unique.begin(), unique.end());

    g.erase(v2);
    V.erase(v2);
}

// ================= DELETE VERTEX =================
void deleteVertex(Graph &g, VertexSet &V, char v)
{
    if (!V.count(v))
        return;

    for (auto &p : g)
    {
        auto &adj = p.second;
        adj.erase(remove_if(adj.begin(), adj.end(),
                            [v](auto &x)
                            { return x.first == v; }),
                  adj.end());
    }
    g.erase(v);
    V.erase(v);
}

// ================= DELETE EDGE =================
void deleteEdge(Graph &g, char u, char v)
{
    if (!g.count(u) || !g.count(v))
        return;

    g[u].erase(remove_if(g[u].begin(), g[u].end(),
                          [v](auto &x)
                          { return x.first == v; }),
               g[u].end());

    if (u != v)
        g[v].erase(remove_if(g[v].begin(), g[v].end(),
                              [u](auto &x)
                              { return x.first == u; }),
                   g[v].end());
}

// ================= MAIN =================
int main()
{
    Graph g1, g2;
    VertexSet V1, V2;

    cout << "--- GRAPH 1 ---\n";
    g1 = inputGraph(V1);

    cout << "--- GRAPH 2 ---\n";
    g2 = inputGraph(V2);

    int ch;
    do
    {
        cout << "\n1.Union 2.Intersection 3.Difference 4.RingSum 5.Complement(G1)"
             << " 6.Fusion 7.Delete Vertex 8.Delete Edge 9.Exit\nChoice: ";
        cin >> ch;

        Graph r;

        if (ch == 1)
            r = unionGraph(g1, g2, V1, V2);
        else if (ch == 2)
            r = intersectionGraph(g1, g2, V1, V2);
        else if (ch == 3)
            r = differenceGraph(g1, g2, V1);
        else if (ch == 4)
            r = ringSumGraph(g1, g2, V1, V2);
        else if (ch == 5)
            r = complementGraph(g1, V1);
        else if (ch == 6)
        {
            char a, b;
            cout << "Enter vertices to fuse: ";
            cin >> a >> b;
            fusion(g1, V1, a, b);
            printGraph(g1);
        }
        else if (ch == 7)
        {
            char v;
            cout << "Enter vertex: ";
            cin >> v;
            deleteVertex(g1, V1, v);
            printGraph(g1);
        }
        else if (ch == 8)
        {
            char u, v;
            cout << "Enter edge (u v): ";
            cin >> u >> v;
            deleteEdge(g1, u, v);
            printGraph(g1);
        }

        if (ch >= 1 && ch <= 5)
        {
            cout << "Result:\n";
            printGraph(r);
        }

    } while (ch != 9);

    return 0;
}
