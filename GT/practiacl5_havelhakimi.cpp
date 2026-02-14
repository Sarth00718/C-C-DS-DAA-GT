#include <bits/stdc++.h>
using namespace std;

void printSequence(vector<pair<int,int>> vertices, string step){
    cout << step << " : ";
    for(auto &v : vertices){
        cout << v.first << " ";
    }
    cout << endl;
}

bool isGraphic(vector<int> deg, vector<vector<int>>& adj) {

    int n = deg.size();

    vector<pair<int,int>> vertices;
    for(int i=0;i<n;i++){
        if(deg[i] < 0) return false;
        vertices.push_back({deg[i], i});
    }

    while(true){

        // Reorder
        sort(vertices.rbegin(), vertices.rend());
        printSequence(vertices,"Reorder");

        if(vertices[0].first == 0){
            cout<<"All degrees reduced to zero.\n";
            return true;
        }

        int d = vertices[0].first;
        int u = vertices[0].second;

        vertices.erase(vertices.begin());
        printSequence(vertices,"Delete");

        if(d > vertices.size()){
            return false;
        }

        
        for(int i=0;i<d;i++){

            vertices[i].first--;

            if(vertices[i].first < 0){
                cout << "Reduce : Negative degree encountered.\n";
                return false;
            }

            int v = vertices[i].second;

            adj[u][v] = 1;
            adj[v][u] = 1;
        }

        printSequence(vertices,"Reduce");
        cout << endl;
    }
}

int main(){

    int n;
    cout << "Enter number of elements in the sequence: ";
    cin >> n;

    vector<int> deg(n);
    cout << "Enter the sequence: ";
    for(int i=0;i<n;i++){
        cin >> deg[i];
    }

    // Initialize adjacency matrix
    vector<vector<int>> adj(n, vector<int>(n,0));

    if(isGraphic(deg,adj)){

        cout << "\nThe sequence is graphical.\n";
        cout << "Adjacency Matrix:\n";

        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                cout << adj[i][j] << " ";
            }
            cout << endl;
        }

    } else{
        cout << "\nThe sequence is NOT graphical.\n";
    }
}
