#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

unordered_map<int, vector<int>> graph;
int timer = 0;

// FETCH USERS
vector<int> fetchUsers()
{
    vector<int> ids;

    cout << "Fetching users from JSONPlaceholder API...\n";

    system("curl -s https://jsonplaceholder.typicode.com/users > users.json");

    ifstream file("users.json");
    string word;

    while (file >> word)
    {
        if (word.find("\"id\":") != string::npos)
        {
            int id;
            file >> id;
            ids.push_back(id);
        }
    }

    return ids;
}

// ADD EDGE
void addEdge(int u, int v)
{
    graph[u].push_back(v);
    graph[v].push_back(u);
}

// GENERATE FRIENDSHIPS
void generateFriends(vector<int> &ids)
{
    srand(time(0));

    cout << "\nGenerating random friendships...\n";

    for (int u : ids)
    {
        int f = 1 + rand() % 3;

        for (int i = 0; i < f; i++)
        {
            int v = ids[rand() % ids.size()];

            if (u != v)
                addEdge(u, v);
        }
    }
}

// PRINT GRAPH
void printGraph()
{
    cout << "\nAdjacency List Representation\n";

    for (auto &p : graph)
    {
        cout << p.first << " -> ";

        for (int v : p.second)
            cout << v << " ";

        cout << endl;
    }
}

// EXPORT GRAPH FOR PYTHON
void exportGraph()
{
    ofstream file("graph_edges.csv");

    for (auto &p : graph)
    {
        for (int v : p.second)
        {
            if (p.first < v)
                file << p.first << "," << v << endl;
        }
    }

    file.close();
    cout << "\nGraph exported to graph_edges.csv\n";
}

// BFS
void BFS(int start)
{
    unordered_set<int> visited;
    queue<int> q;

    visited.insert(start);
    q.push(start);

    cout << "\nBFS Traversal:\n";

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (int v : graph[u])
        {
            if (!visited.count(v))
            {
                visited.insert(v);
                q.push(v);
            }
        }
    }

    cout << endl;
}

// DFS
void DFS(int u, unordered_set<int> &visited)
{
    visited.insert(u);
    cout << u << " ";

    for (int v : graph[u])
    {
        if (!visited.count(v))
            DFS(v, visited);
    }
}

// ARTICULATION DFS
void articulationDFS(int u, int parent,
                     unordered_set<int> &visited,
                     unordered_map<int, int> &disc,
                     unordered_map<int, int> &low,
                     unordered_set<int> &artPoints)
{
    visited.insert(u);
    disc[u] = low[u] = ++timer;

    int children = 0;

    for (int v : graph[u])
    {
        if (!visited.count(v))
        {
            children++;

            articulationDFS(v, u, visited, disc, low, artPoints);

            low[u] = min(low[u], low[v]);

            if (parent == -1 && children > 1)
                artPoints.insert(u);

            if (parent != -1 && low[v] >= disc[u])
                artPoints.insert(u);
        }
        else if (v != parent)
        {
            low[u] = min(low[u], disc[v]);
        }
    }
}

// FIND ARTICULATION POINTS
void findArticulationPoints()
{
    unordered_set<int> visited;
    unordered_map<int, int> disc, low;
    unordered_set<int> artPoints;

    timer = 0;

    for (auto &p : graph)
    {
        if (!visited.count(p.first))
            articulationDFS(p.first, -1, visited, disc, low, artPoints);
    }

    cout << "\nArticulation Points:\n";

    for (int v : artPoints)
        cout << v << " ";

    cout << endl;
}

// BRIDGE DFS
void bridgeDFS(int u, int parent,
               unordered_set<int> &visited,
               unordered_map<int, int> &disc,
               unordered_map<int, int> &low)
{
    visited.insert(u);
    disc[u] = low[u] = ++timer;

    for (int v : graph[u])
    {
        if (v == parent)
            continue;

        if (!visited.count(v))
        {
            bridgeDFS(v, u, visited, disc, low);

            low[u] = min(low[u], low[v]);

            if (low[v] > disc[u])
                cout << u << " - " << v << endl;
        }
        else
        {
            low[u] = min(low[u], disc[v]);
        }
    }
}

// FIND BRIDGES
void findBridges()
{
    unordered_set<int> visited;
    unordered_map<int, int> disc, low;

    timer = 0;

    cout << "\nCut Edges (Bridges):\n";

    for (auto &p : graph)
    {
        if (!visited.count(p.first))
            bridgeDFS(p.first, -1, visited, disc, low);
    }
}

// KARGER MIN CUT
int kargerMinCut(vector<pair<int, int>> edges, vector<int> vertices)
{
    unordered_map<int, int> parent;

    for (int v : vertices)
        parent[v] = v;

    int verticesLeft = vertices.size();

    while (verticesLeft > 2)
    {
        int r = rand() % edges.size();

        int u = edges[r].first;
        int v = edges[r].second;

        int set1 = parent[u];
        int set2 = parent[v];

        if (set1 == set2)
            continue;

        cout << "Contracting edge (" << u << "," << v << ")\n";

        for (auto &p : parent)
        {
            if (p.second == set2)
                p.second = set1;
        }

        verticesLeft--;
    }

    int cut = 0;

    for (auto &e : edges)
        if (parent[e.first] != parent[e.second])
            cut++;

    return cut;
}

// RUN KARGER
void runKarger()
{
    vector<pair<int, int>> edges;
    vector<int> vertices;

    for (auto &p : graph)
    {
        vertices.push_back(p.first);

        for (int v : p.second)
            edges.push_back({p.first, v});
    }

    int minCut = 9999;

    cout << "\nRunning Karger Randomized Min Cut\n";

    for (int i = 0; i < 10; i++)
    {
        int cut = kargerMinCut(edges, vertices);

        cout << "Iteration " << i + 1 << " Cut = " << cut << endl;

        minCut = min(minCut, cut);
    }

    cout << "\nGlobal Minimum Cut = " << minCut << endl;
}

int main()
{
    vector<int> users = fetchUsers();

    cout << "Total Users: " << users.size() << endl;

    generateFriends(users);

    exportGraph();  // for Python visualization

    printGraph();

    BFS(users[0]);

    cout << "\nDFS Traversal:\n";
    unordered_set<int> visited;
    DFS(users[0], visited);

    cout << endl;

    findArticulationPoints();
    findBridges();

    runKarger();

    return 0;
}