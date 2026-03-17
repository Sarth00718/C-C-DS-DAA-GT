#include <bits/stdc++.h>
using namespace std;

void pruferToTree(vector<int> prufer) {

    int m = prufer.size();
    int n = m + 2;

    cout << "\nTotal Vertices = " << n << endl;

    vector<int> degree(n + 1, 1);
    vector<pair<int,int>> edges;

    cout << "\nInitial Degrees:\n";
    for(int i = 1; i <= n; i++)
        cout << degree[i] << " ";
    cout << endl;

    for(int x : prufer)
        degree[x]++;

    cout << "\nAfter Updating with Prufer Code:\n";
    for(int i = 1; i <= n; i++)
        cout << degree[i] << " ";
    cout << endl;

    cout << "\n---------------------------------\n";

    for(int i = 0; i < m; i++) {

        int leaf = -1;

        for(int j = 1; j <= n; j++) {
            if(degree[j] == 1) {
                leaf = j;
                break;
            }
        }

        cout << "\nStep " << i+1 << ":\n";
        cout << "Leaf = " << leaf << endl;
        cout << "Edge Added: " << leaf << " - " << prufer[i] << endl;

        edges.push_back({leaf, prufer[i]});

        degree[leaf]--;
        degree[prufer[i]]--;

        cout << "Degrees: ";
        for(int j = 1; j <= n; j++)
            cout << degree[j] << " ";
        cout << endl;
    }

    // Final edge
    int u = -1, v = -1;
    for(int i = 1; i <= n; i++) {
        if(degree[i] == 1) {
            if(u == -1)
                u = i;
            else
                v = i;
        }
    }

    cout << "\nFinal Edge:\n";
    cout << u << " - " << v << endl;

    edges.push_back({u, v});

    // Print Final Tree
    cout << "\n=============================\n";
    cout << "Final Tree Edges:\n";
    for(auto e : edges)
        cout << e.first << " - " << e.second << endl;
}

int main() {

    int m;
    cout << "Enter length of Prufer Code: ";
    cin >> m;

    vector<int> prufer(m);

    cout << "Enter Prufer Code: ";
    for(int i = 0; i < m; i++)
        cin >> prufer[i];

    pruferToTree(prufer);

    return 0;
}
