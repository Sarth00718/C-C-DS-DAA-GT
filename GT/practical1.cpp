#include <bits/stdc++.h>
using namespace std;

int main()
{
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    int directed;
    cout << "Enter 1 for Directed graph, 0 for Undirected graph: ";
    cin >> directed;

    vector<vector<int>> adjMatrix(V, vector<int>(V, 0));
    vector<vector<int>> adjList(V);
    vector<vector<int>> incidenceMatrix(V, vector<int>(E, 0));

    cout << "Enter edges (u v):\n";
    for (int i = 0; i < E; i++)
    {
        int u, v;
        cin >> u >> v;

        // AM
        adjMatrix[u][v] = 1;
        if (!directed)
            adjMatrix[v][u] = 1;

        // AL
        adjList[u].push_back(v);
        if (!directed)
            adjList[v].push_back(u);

        // IM
        if (directed)
        {
            incidenceMatrix[u][i] = 1;
            incidenceMatrix[v][i] = -1;
        }
        else
        {
            incidenceMatrix[u][i] = 1;
            incidenceMatrix[v][i] = 1;
        }
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < V; j++)
        {
            cout << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\nAdjacency List:\n";
    for (int i = 0; i < V; i++)
    {
        cout << i << " -> ";+-------------------------------
        for (int x : adjList[i])
            cout << x << " ";
        cout << endl;
    }

    cout << "\nIncidence Matrix:\n";
    for (int i = 0; i < V; i++)
    {
        for (int j = 0; j < E; j++)
        {
            cout << incidenceMatrix[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\nAdjacency Matrix:\n";
    cout << "Memory Used = V * V = " << V << " * " << V << " = " << V * V << " units\n";
    cout << "Add Edge: O(1)\nRemove Edge: O(1)\n";

    cout << "\nAdjacency List:\n";
    cout << "Memory Used = V + E = " << V << " + " << E << " = " << V + E << " units\n";
    cout << "Add Edge: O(1)\nRemove Edge: O(E)\n";

    cout << "\nIncidence Matrix:\n";
    cout << "Memory Used = V * E = " << V << " * " << E << " = " << V * E << " units\n";
    cout << "Add Edge: Requires new column (Costly)\nRemove Edge: Requires column removal (Costly)\n";

    return 0;
}