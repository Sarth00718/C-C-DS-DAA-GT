#include <bits/stdc++.h>
using namespace std;

vector<pair<int,int>> pruferToTree(vector<int> prufer, int n) {

    vector<int> degree(n+1,1);

    for(int x : prufer)
        degree[x]++;

    vector<pair<int,int>> edges;

    for(int i = 0; i < prufer.size(); i++) {

        int leaf;
        for(int j = 1; j <= n; j++) {
            if(degree[j] == 1) {
                leaf = j;
                break;
            }
        }

        edges.push_back({leaf, prufer[i]});
        degree[leaf]--;
        degree[prufer[i]]--;
    }

    int u=-1,v=-1;
    for(int i=1;i<=n;i++) {
        if(degree[i]==1) {
            if(u==-1) u=i;
            else v=i;
        }
    }

    edges.push_back({u,v});

    return edges;
}


void st(int n) {

    int length = n - 2;
    long long total = pow(n, n-2);

    cout << "\nUsing Cayley's Formula:\n";
    cout << "Total Spanning Trees = " << n << "^(" << n-2 << ") = " 
         << total << endl;

    cout << "\nAll Spanning Trees:\n\n";

    vector<int> prufer(length,1);

    for(long long i = 0; i < total; i++) {

        long long temp = i;

        for(int j = 0; j < length; j++) {
            prufer[j] = (temp % n) + 1;
            temp /= n;  
        }

        cout << "Prufer Code: ";
        for(int x : prufer)
            cout << x << " ";
        cout << endl;

        vector<pair<int,int>> tree = pruferToTree(prufer, n);

        cout << "Tree Edges: ";
        for(auto e : tree)
            cout << "(" << e.first << "-" << e.second << ") ";
        cout << "\n\n";
    }
}

int main() {

    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    st(n);

    return 0;
}
