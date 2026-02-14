#include <bits/stdc++.h>
using namespace std;

void treeToPrufer(vector<vector<int>> adj, int n) {

    vector<int> degree(n + 1);

    for (int i = 1; i <= n; i++) {
-        degree[i] = adj[i].size();
    }

    vector<int> prufer;

    for (int k = 0; k < n - 2; k++) {

        int leaf;
        for (int i = 1; i <= n; i++) {
            if (degree[i] == 1) {
                leaf = i;
                break;
            }
        }

        int neighbor;
        for (int v : adj[leaf]) {
            if (degree[v] > 0) {
                neighbor = v;
                break;
            }
        }

        prufer.push_back(neighbor);

        degree[leaf]--;
        degree[neighbor]--;
    }

    cout << "Prufer Code: ";
    for (int x : prufer)
        cout << x << " ";
}
