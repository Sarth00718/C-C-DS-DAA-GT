/* KTH SMALLEST NUMBER IN MULTIPLICATION TABLE

Given integers m, n, and k, return the kth smallest element in the m x n multiplication table.
The multiplication table mat[i][j] == i * j (1-indexed).

Example 1:
Input: m = 3, n = 3, k = 5
Output: 3

Example 2:
Input: m = 2, n = 3, k = 6
Output: 6
*/

#include <iostream>
#include <algorithm>
using namespace std;

int findKthNumber(int m, int n, int k) {
    int low = 1, high = m * n;
    while (low < high) {
        int mid = low + (high - low) / 2;
        int count = 0;
        for (int i = 1; i <= m; ++i)
            count += min(n, mid / i);
        if (count < k)
            low = mid + 1;
        else
            high = mid;
    }
    return low;
}

int main() {
    int m, n, k;
    cout << "Enter m, n, and k: ";
    cin >> m >> n >> k;

    int result = findKthNumber(m, n, k);
    cout << "Kth Smallest Number: " << result << endl;

    return 0;
}