#include <bits/stdc++.h>
using namespace std;

bool areIsomorphic(vector<vector<int>> &g1,
                   vector<vector<int>> &g2,
                   int n)
{
    // Step 2: Compare degree sequences
    vector<int> deg1(n, 0), deg2(n, 0);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            deg1[i] += g1[i][j];
            deg2[i] += g2[i][j];
        }
    }

    sort(deg1.begin(), deg1.end());
    sort(deg2.begin(), deg2.end());

    if (deg1 != deg2)
        return false;

    // Step 3: Try all vertex permutations
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);

    do
    {
        bool same = true;

        for (int i = 0; i < n && same; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (g1[i][j] != g2[perm[i]][perm[j]])
                {
                    same = false;
                    break;
                }
            }
        }

        if (same)
            return true;

    } while (next_permutation(perm.begin(), perm.end()));

    return false;
}

int main()
{
    int n1, n2;

    cout << "Enter number of vertices of Graph 1: ";
    cin >> n1;

    cout << "Enter number of vertices of Graph 2: ";
    cin >> n2;

    // Step 1: Check number of nodes
    if (n1 != n2)
    {
        cout << "Graphs are NOT Isomorphic (different number of vertices)\n";
        return 0;
    }

    int n = n1;

    vector<vector<int>> g1(n, vector<int>(n));
    vector<vector<int>> g2(n, vector<int>(n));

    cout << "Enter adjacency matrix of Graph 1:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> g1[i][j];

    cout << "Enter adjacency matrix of Graph 2:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> g2[i][j];

    if (areIsomorphic(g1, g2, n))
        cout << "Graphs are Isomorphic\n";
    else
        cout << "Graphs are NOT Isomorphic\n";

    return 0;
}
