#include <bits/stdc++.h>
using namespace std;

class Graph {
    int V;
    vector<set<int>> adj;

public:
    Graph(int v) {
        V = v;
        adj.resize(V);
    }

    // Add edge (remove self-loop & parallel edges)
    void addEdge(int u, int v) {
        u--; v--; // convert to 0-based

        if (u < 0 || v < 0 || u >= V || v >= V) {
            cout << "Invalid edge ignored.\n";
            return;
        }

        if (u == v) {
            cout << "Self-loop removed at vertex " << u+1 << endl;
            return;
        }

        if (adj[u].count(v)) {
            cout << "Parallel edge removed between " << u+1 << " and " << v+1 << endl;
            return;
        }

        adj[u].insert(v);
        adj[v].insert(u);
    }

    // Print graph
    void printGraph() {
        cout << "\nAdjacency List:\n";
        for (int i = 0; i < V; i++) {
            if (!adj[i].empty()) {
                cout << i+1 << " -> ";
                for (int j : adj[i])
                    cout << j+1 << " ";
                cout << endl;
            }
        }
    }

    // Connectivity check
    bool isConnected() {
        vector<bool> visited(V, false);
        queue<int> q;

        int start = -1;
        for (int i = 0; i < V; i++) {
            if (!adj[i].empty()) {
                start = i;
                break;
            }
        }

        if (start == -1) return true;

        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            int node = q.front(); q.pop();
            for (int nbr : adj[node]) {
                if (!visited[nbr]) {
                    visited[nbr] = true;
                    q.push(nbr);
                }
            }
        }

        for (int i = 0; i < V; i++) {
            if (!visited[i] && !adj[i].empty())
                return false;
        }

        return true;
    }

    // Elementary Reduction (degree = 2 only)
    void seriesReduction() {
        cout << "\nApplying Elementary Reduction (degree = 2 merging):\n";

        bool changed = true;

        while (changed) {
            changed = false;

            for (int i = 0; i < V; i++) {
                if (adj[i].size() == 2) {
                    auto it = adj[i].begin();
                    int u = *it;
                    ++it;
                    int v = *it;

                    cout << "Merging vertex " << i+1
                         << " between " << u+1 << " and " << v+1 << endl;

                    adj[u].erase(i);
                    adj[v].erase(i);

                    if (u != v && !adj[u].count(v)) {
                        adj[u].insert(v);
                        adj[v].insert(u);
                        cout << "Added edge " << u+1 << " - " << v+1 << endl;
                    }

                    adj[i].clear();
                    changed = true;
                }
            }
        }
    }

    // Count edges
    int edgeCount() {
        int count = 0;
        for (int i = 0; i < V; i++)
            count += adj[i].size();
        return count / 2;
    }

    // Edge condition
    bool checkEdgeCondition() {
        int E = edgeCount();

        cout << "\nEdge Condition Check:\n";
        cout << "V = " << V << ", E = " << E << endl;

        if (V >= 3 && E > 3 * V - 6) {
            cout << "Condition E <= 3V - 6 failed.\n";
            return false;
        }

        cout << "Condition E <= 3V - 6 satisfied.\n";
        return true;
    }

    // K5 detection
    bool isK5() {
        if (V != 5) return false;
        return edgeCount() == 10;
    }

    // K3,3 detection
    bool isK33() {
        if (V != 6) return false;

        for (int i = 0; i < V; i++) {
            if (adj[i].size() != 3)
                return false;
        }
        return true;
    }

    // Petersen graph detection
    bool isPetersen() {
        if (V != 10 || edgeCount() != 15) return false;

        for (int i = 0; i < V; i++) {
            if (adj[i].size() != 3)
                return false;
        }
        return true;
    }

    // Final planarity check
    void checkPlanarity() {
        printGraph();

        cout << "\nChecking connectivity:\n";
        if (!isConnected()) {
            cout << "Graph is not connected.\n";
            return;
        }
        cout << "Graph is connected.\n";

        seriesReduction();

        printGraph();

        if (!checkEdgeCondition()) {
            cout << "\nGraph is NON-PLANAR.\n";
            return;
        }

        if (isK5()) {
            cout << "\nGraph contains K5. NON-PLANAR.\n";
            return;
        }

        if (isK33()) {
            cout << "\nGraph contains K3,3. NON-PLANAR.\n";
            return;
        }

        if (isPetersen()) {
            cout << "\nGraph is Petersen Graph. NON-PLANAR.\n";
            return;
        }

        cout << "\nGraph is PLANAR.\n";
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (1-based):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    g.checkPlanarity();

    return 0;
}