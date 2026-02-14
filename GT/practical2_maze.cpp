#include <bits/stdc++.h>
using namespace std;

int main() {

    vector<vector<int>> grid = {
        {1,1,1,1,1,1,1,1,1,1},
        {2,0,0,0,1,0,0,0,0,1},
        {1,0,1,0,1,0,1,1,0,1},
        {1,0,1,0,0,0,0,1,0,1},
        {1,0,1,1,1,1,0,1,0,1},
        {1,0,0,0,0,1,0,0,0,1},
        {1,1,1,1,0,1,1,1,0,1},
        {1,0,0,1,0,0,0,1,0,1},
        {1,0,1,1,1,1,0,0,0,2},
        {1,1,1,1,1,1,1,1,1,1}
    };

    int R = grid.size(), C = grid[0].size();

    pair<int,int> start, end;
    bool first = true;
    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++){
            if(grid[i][j] == 2){
                if(first){ start = make_pair(i,j); first=false; }
                else end = make_pair(i,j);
            }
        }
    }

    vector<vector<char>> show(R, vector<char>(C,'*'));
    show[start.first][start.second] = 'A';
    show[end.first][end.second] = 'B';

    char label = 'C';
    int nodeCount = 0;

    for(int i=1;i<R-1;i++){
        for(int j=1;j<C-1;j++){
            if(grid[i][j] == 0){
                int open = 0;
                if(grid[i-1][j]==0) open++;
                if(grid[i+1][j]==0) open++;
                if(grid[i][j-1]==0) open++;
                if(grid[i][j+1]==0) open++;

                if(open != 2 || grid[i-1][j] != grid[i+1][j]){
                    show[i][j] = label++;
                    nodeCount++;
                } else {
                    show[i][j] = '.';
                }
            }
        }
    }

    cout << nodeCount + 2 << endl;

    for(int i=0;i<R;i++){
        for(int j=0;j<C;j++){
            cout << show[i][j] << " ";
        }
        cout << endl;
    }

    queue<pair<int,int>> q;
    vector<vector<int>> dist(R, vector<int>(C, -1));
    vector<vector<pair<int,int>>> parent(R, vector<pair<int,int>>(C));

    q.push(start);
    dist[start.first][start.second] = 0;

    int dx[4]={-1,1,0,0};
    int dy[4]={0,0,-1,1};

    while(!q.empty()){
        pair<int,int> cur = q.front(); q.pop();
        int x = cur.first;
        int y = cur.second;

        for(int k=0;k<4;k++){
            int nx = x + dx[k];
            int ny = y + dy[k];
            if(nx>=0 && ny>=0 && nx<R && ny<C){
                if(show[nx][ny] != '*' && dist[nx][ny] == -1){
                    dist[nx][ny] = dist[x][y] + 1;
                    parent[nx][ny] = make_pair(x,y);
                    q.push(make_pair(nx,ny));
                }
            }
        }
    }

    vector<pair<int,int>> path;
    pair<int,int> cur = end;
    while(!(cur.first == start.first && cur.second == start.second)){
        path.push_back(cur);
        cur = parent[cur.first][cur.second];
    }
    path.push_back(start);
    reverse(path.begin(), path.end());

    vector<char> nodePath;
    for(int i=0;i<path.size();i++){
        char ch = show[path[i].first][path[i].second];
        if(ch != '.') nodePath.push_back(ch);
    }

    cout << "Path: ";
    for(int i=0;i<nodePath.size();i++){
        cout << nodePath[i];
        if(i+1<nodePath.size()) cout << " -> ";
    }
    cout << endl;

    cout << "Total nodes: " << dist[end.first][end.second] << endl;
    cout << "Total edges: " << nodePath.size() - 1 << endl;

    return 0;
}
