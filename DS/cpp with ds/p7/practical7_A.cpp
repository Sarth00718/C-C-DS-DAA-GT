#include <iostream>
#include <iomanip>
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

int main() {
    int undirectedAdjMatrix[V][V]; // For undirected graph
    int directedAdjMatrix[V][V];   // For directed graph
    string nodes[V] = {"A", "B", "C", "D", "E"}; // Department names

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

    return 0;
} 