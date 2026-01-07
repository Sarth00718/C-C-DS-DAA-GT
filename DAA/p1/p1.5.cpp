/* CONTAINER WITH MOST WATER

You are given an integer array height of length n. There are n vertical lines drawn such that the two endpoints 
of the ith line are (i, 0) and (i, height[i]).
Find two lines that together with the x-axis form a container, such that the container contains the most water.
Return the maximum amount of water a container can store.

Example 1:
Input: height = [1,8,6,2,5,4,8,3,7]
Output: 49

Example 2:
Input: height = [1,1]
Output: 1
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> height(n);
    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; ++i) {
        cin >> height[i];
    }

    int i = 0;
    int j = n - 1;
    int curr = 0;
    int result = 0;

    while (i < j) {
        curr = (j - i) * min(height[i], height[j]);
        result = max(result, curr);

        if (height[i] <= height[j]) {
            i++;
        } else {
            j--;
        }
    }

    cout << "Maximum Water Container Area: " << result << endl;
    return 0;
}