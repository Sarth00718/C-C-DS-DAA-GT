/* SINGLE ELEMENT IN A SORTED ARRAY

You are given a sorted array of integers where every element appears exactly twice, except for one element which appears only once.

Return the single element that appears only once.

Your solution must run in O(log n) time and O(1) space.

Example 1:
Input: nums = [1,1,2,3,3,4,4,8,8]
Output: 2

Example 2:
Input: nums = [3,3,7,7,10,11,11]
Output: 10
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter " << n << " sorted elements:\n";
    for (int i = 0; i < n; ++i)
        cin >> nums[i];

    int left = 0, right = n - 2;
    while (left <= right) {
        int mid1 = (left + right) / 2;
        int mid2 = (mid1 % 2 == 0) ? mid1 + 1 : mid1 - 1;

        if (nums[mid1] == nums[mid2])
            left = mid1 + 1;
        else
            right = mid1 - 1;
    }

    cout << "Single Element: " << nums[left] << endl;
    return 0;
}