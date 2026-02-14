#include <bits/stdc++.h>
using namespace std;

void pruferToTree(vector<int> prufer) {

    int m = prufer.size();
    int n = m + 2;

    vector<int> degree(n + 1, 1);

    for (int x : prufer) {
        degree[x]++;
    }

    cout << "Edges of the Tree:\n";

    for (int i = 0; i < m; i++) {

        int leaf;
        for (int j = 1; j <= n; j++) {
            if (degree[j] == 1) {
                leaf = j;
                break;
            }
        }

        cout << leaf << " - " << prufer[i] << endl;

        degree[leaf]--;
        degree[prufer[i]]--;
    }

    int u = -1, v = -1;

    for (int i = 1; i <= n; i++) {
        if (degree[i] == 1) {
            if (u == -1)
                u = i;
            else
                v = i;
        }
    }

    cout << u << " - " << v << endl;
}

int main() {

    int m;
    cout << "Enter length of Prufer Code: ";
    cin >> m;

    vector<int> prufer(m);

    cout << "Enter Prufer Code: ";
    for (int i = 0; i < m; i++) {
        cin >> prufer[i];
    }

    pruferToTree(prufer);

    return 0;
}
