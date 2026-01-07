#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <stack>
#include <limits.h>

#define V 5 
using namespace std;

void init(int adjMatrix[V][V]) {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            adjMatrix[i][j] = 0;
        }
    }
}

void insertUndirectedEdge(int adjMatrix[V][V], int i, int j) {
    adjMatrix[i][j] = 1; // Edge from i to j
    adjMatrix[j][i] = 1; // Edge from j to i (undirected)
}

void insertDirectedEdge(int adjMatrix[V][V], int i, int j) {
    adjMatrix[i][j] = 1; // Edge from i to j (directed)
}

void printAdjMatrix(int adjMatrix[V][V], const string nodes[V]) {
    cout << "Adjacency Matrix:\n";

    cout << "    ";
    for (int i = 0; i < V; i++) {
        cout << setw(3) << nodes[i] << " "; // Print department names
    }
    cout << endl;

    for (int i = 0; i < V; i++) {
        cout << setw(3) << nodes[i] << " "; // Print department name
        for (int j = 0; j < V; j++) {
            cout << setw(3) << adjMatrix[i][j] << " "; // Print adjacency values
        }
        cout << endl;
    }
}

void DFS(int adjMatrix[V][V]) {
    vector<bool> visited(V, false);
    stack<int> s;
    s.push(0); 

    cout << "Depth-First Search starting from Department A:\n";
    while (!s.empty()) {
        int v = s.top();
        s.pop();

        if (!visited[v]) {
            visited[v] = true;
            cout << "Visited: " << v << endl;

            for (int i = V - 1; i >= 0; i--) { 
                if (adjMatrix[v][i] == 1 && !visited[i]) {
                    s.push(i);
                }
            }
        }
    }
}

void BFS(int adjMatrix[V][V]) {
    vector<bool> visited(V, false);
    queue<int> q;
    visited[0] = true; 
    q.push(0);

    cout << "Breadth-First Search starting from Department A:\n";
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << "Visited: " << v << endl;

        for (int i = 0; i < V; i++) {
            if (adjMatrix[v][i] == 1 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }
}

void shortestPathBFS(int adjMatrix[V][V], int start, int end) {
    vector<int> parent(V, -1);
    vector<bool> visited(V, false);
    queue<int> q;
    
    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int i = 0; i < V; i++) {
            if (adjMatrix[v][i] == 1 && !visited[i]) {
                visited[i] = true;
                parent[i] = v;
                q.push(i);

                if (i == end) {
                    vector<int> path;
                    for (int j = end; j != -1; j = parent[j]) {
                        path.push_back(j);
                    }
                    cout << "Shortest path from A to D: ";
                    for (int j = path.size() - 1; j >= 0; j--) {
                        cout << (char)(path[j] + 'A') << " ";
                    }
                    cout << endl;
                    return;
                }
            }
        }
    }
    cout << "No path found from A to D." << endl;
}

int main() {
    int undirectedAdjMatrix[V][V]; // For undirected graph
    int directedAdjMatrix[V][V];   // For directed graph
    string nodes[V] = {"A", "B ", "C", "D", "E"}; // Department names

    init(undirectedAdjMatrix);
    init(directedAdjMatrix);

    insertUndirectedEdge(undirectedAdjMatrix, 0, 1); // A-B
    insertUndirectedEdge(undirectedAdjMatrix, 0, 2); // A-C
    insertUndirectedEdge(undirectedAdjMatrix, 1, 2); // B-C
    insertUndirectedEdge(undirectedAdjMatrix, 1, 3); // B-D
    insertUndirectedEdge(undirectedAdjMatrix, 2, 3); // C-D
    insertUndirectedEdge(undirectedAdjMatrix, 3, 4); // D-E
    insertUndirectedEdge(undirectedAdjMatrix, 4, 0); // E-A

    insertDirectedEdge(directedAdjMatrix, 0, 1); // A -> B
    insertDirectedEdge(directedAdjMatrix, 1, 2); // B -> C
    insertDirectedEdge(directedAdjMatrix, 2, 3); // C -> D
    insertDirectedEdge(directedAdjMatrix, 3, 4); // D -> E
    insertDirectedEdge(directedAdjMatrix, 4, 0); // E -> A

    cout << "Undirected Graph:\n";
    printAdjMatrix(undirectedAdjMatrix, nodes);

    cout << "\nDirected Graph:\n";
    printAdjMatrix(directedAdjMatrix, nodes);

    DFS(undirectedAdjMatrix);
    BFS(undirectedAdjMatrix);
    shortestPathBFS(undirectedAdjMatrix, 0, 3); // Find shortest path from A to D

    return 0;
}