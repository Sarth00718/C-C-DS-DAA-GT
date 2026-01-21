#include <bits/stdc++.h>
using namespace std;

// Graph: vertex -> list of (vertex, weight)
using Graph = map<char, vector<pair<char, int>>>;
using VertexSet = set<char>;

// Print graph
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
    }
}

// Input graph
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
                g[v].push_back({u, w}); // avoid double for self-loop
        }
    }
    return g;
}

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

// Complement
Graph complementGraph(const Graph &g1, const VertexSet &V1)
{
    Graph r;
    for (char u : V1)
        r[u];
    for (char u : V1)
    {
        for (char v : V1)
        {
            if (u <= v && !hasEdge(g1, u, v))
            {
                r[u].push_back({v, 1});
                if (u != v)
                    r[v].push_back({u, 1});
            }
        }
    }
    return r;
}

// Union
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

// Intersection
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
                auto e1 = getEdges(g1, u, v), e2 = getEdges(g2, u, v);
                for (int x : e1)
                    if (find(e2.begin(), e2.end(), x) != e2.end())
                    {
                        r[u].push_back({v, x});
                        if (u != v)
                            r[v].push_back({u, x});
                    }
            }
        }
    }
    return r;
}

// Difference G1 - G2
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
                auto e1 = getEdges(g1, u, v), e2 = getEdges(g2, u, v);
                for (int x : e1)
                    if (find(e2.begin(), e2.end(), x) == e2.end())
                    {
                        r[u].push_back({v, x});
                        if (u != v)
                            r[v].push_back({u, x});
                    }
            }
        }
    }
    return r;
}

// Ring Sum (symmetric difference)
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
                auto e1 = getEdges(g1, u, v), e2 = getEdges(g2, u, v);
                for (int x : e1)
                    if (find(e2.begin(), e2.end(), x) == e2.end())
                    {
                        r[u].push_back({v, x});
                        if (u != v)
                            r[v].push_back({u, x});
                    }
                for (int x : e2)
                    if (find(e1.begin(), e1.end(), x) == e1.end())
                    {
                        r[u].push_back({v, x});
                        if (u != v)
                            r[v].push_back({u, x});
                    }
            }
        }
    }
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

// Fusion of two vertices
void fusion(Graph &g, VertexSet &V, char v1, char v2)
{
    if (!V.count(v1) || !V.count(v2) || v1 == v2)
        return;

    for (auto &p : g[v2])
    {
        char nei = p.first;
        int w = p.second;

        char newNeighbor = (nei == v2 ? v1 : nei);

        if (!edgeExists(g, v1, newNeighbor, w))
            g[v1].push_back({newNeighbor, w});

        for (auto &x : g[nei])
        {
            if (x.first == v2)
                x.first = v1;
        }
    }

    g.erase(v2);
    V.erase(v2);
}

// Delete vertex
void deleteVertex(Graph &g, VertexSet &V, char v)
{
    if (!V.count(v))
        return;
    for (auto &p : g)
    {
        auto &adj = p.second;
        adj.erase(remove_if(adj.begin(), adj.end(),
                            [v](const pair<char, int> &x)
                            { return x.first == v; }),
                  adj.end());
    }
    g.erase(v);
    V.erase(v);
}
// Delete edge
void deleteEdge(Graph &g, char v1, char v2)
{
    if (!g.count(v1) || !g.count(v2))
        return;
    auto &adj1 = g[v1];
    adj1.erase(remove_if(adj1.begin(), adj1.end(),
                         [v2](const pair<char, int> &x)
                         { return x.first == v2; }),
               adj1.end());
    if (v1 != v2)
    {
        auto &adj2 = g[v2];
        adj2.erase(remove_if(adj2.begin(), adj2.end(),
                             [v1](const pair<char, int> &x)
                             { return x.first == v1; }),
                   adj2.end());
    }
}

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
             << " 6.Fusion 7.Vertex Delete 8.Edge Delete 9.Exit: ";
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
            cout << "Enter two vertices to fuse: ";
            cin >> a >> b;
            fusion(g1, V1, a, b);
            cout << "Graph after fusion:\n";
            printGraph(g1);
        }
        else if (ch == 7)
        {
            char v;
            cout << "Enter vertex to delete: ";
            cin >> v;
            deleteVertex(g1, V1, v);
            cout << "Graph after vertex deletion:\n";
            printGraph(g1);
        }
        else if (ch == 8)
        {
            char u, v;
            cout << "Enter edge (u v) to delete: ";
            cin >> u >> v;
            deleteEdge(g1, u, v);
            cout << "Graph after edge deletion:\n";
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
