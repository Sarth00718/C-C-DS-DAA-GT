/* THE K WEAKEST ROWS IN A MATRIX

You are given an m x n binary matrix mat of 1's (soldiers) and 0's (civilians). Soldiers are always positioned before civilians in each row.

A row i is weaker than row j if:
- It has fewer soldiers than row j
- Or both have the same number of soldiers and i < j

Return the indices of the k weakest rows in the matrix ordered from weakest to strongest.

Example 1:
Input: mat = 
[[1,1,0,0,0],
 [1,1,1,1,0],
 [1,0,0,0,0],
 [1,1,0,0,0],
 [1,1,1,1,1]], k = 3
Output: [2,0,3]

Example 2:
Input: mat = 
[[1,0,0,0],
 [1,1,1,1],
 [1,0,0,0],
 [1,0,0,0]], k = 2
Output: [0,2]
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int m, n, k;
    cout << "Enter number of rows and columns: ";
    cin >> m >> n;

    vector<vector<int>> mat(m, vector<int>(n));
    cout << "Enter matrix elements row-wise:\n";
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j)
            cin >> mat[i][j];

    cout << "Enter k: ";
    cin >> k;

    vector<pair<int, int>> strength;
    for (int i = 0; i < m; ++i) {
        int cnt = count(mat[i].begin(), mat[i].end(), 1);
        strength.push_back({cnt, i});
    }

    sort(strength.begin(), strength.end());

    cout << "Indices of " << k << " weakest rows: ";
    for (int i = 0; i < k; ++i)
        cout << strength[i].second << " ";
    cout << endl;

    return 0;
}