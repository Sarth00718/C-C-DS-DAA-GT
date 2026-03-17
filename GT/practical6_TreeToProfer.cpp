#include <bits/stdc++.h>
using namespace std;

void treeToPrufer(int n, vector<vector<int>>& adj) {

    vector<int> degree(n + 1, 0);

    for(int i = 1; i <= n; i++)
        degree[i] = adj[i].size();

    cout << "\nInitial Degrees:\n";
    for(int i = 1; i <= n; i++)
        cout << degree[i] << " ";
    cout << endl;

    vector<int> prufer;

    cout << "\n---------------------------------\n";

    for(int step = 1; step <= n - 2; step++) {

        int leaf = -1;

        for(int i = 1; i <= n; i++) {
            if(degree[i] == 1) {
                leaf = i;
                break;
            }
        }

        int neighbor;
        for(int v : adj[leaf]) {
            if(degree[v] > 0) {
                neighbor = v;
                break;
            }
        }

        cout << "\nStep " << step << ":\n";
        cout << "Leaf Removed = " << leaf << endl;
        cout << "Added to Prufer Code = " << neighbor << endl;

        prufer.push_back(neighbor);

        degree[leaf]--;
        degree[neighbor]--;

        cout << "Degrees: ";
        for(int i = 1; i <= n; i++)
            cout << degree[i] << " ";
        cout << endl;
    }

    cout << "\n=============================\n";
    cout << "Final Prufer Code:\n";
    for(int x : prufer)
        cout << x << " ";
    cout << endl;
}

int main() {

    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    vector<vector<int>> adj(n + 1);

    cout << "Enter " << n - 1 << " edges (u v):\n";

    for(int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    treeToPrufer(n, adj);

    return 0;
}
