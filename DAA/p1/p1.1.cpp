/* TWO SUM

Given an array of integers numbers and an integer target, return indices of the two numbers such that they add up to target.
You may assume that each input would have exactly one solution, and you may not use the same element twice. You can return the answer
in any order.
 
Example 1:

Input: nums = [2,7,11,15], target = 9
Output: [0,1]
Explanation: Because nums[0] + nums[1] == 9, we return [0, 1].

Example 2:

Input: nums = [3,2,4], target = 6
Output: [1,2]

Example 3:

Input: nums = [3,3], target = 6
Output: [0,1]

*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main()
{
    int n, target;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; ++i)
    {
        cin >> nums[i];
    }

    cout << "Enter target sum: ";
    cin >> target;

    // int start = 0;
    // int end = nums.size() - 1;

    // while (start < end) {
    //     int sum = nums[start] + nums[end];
    //     if (sum == target) {
    //         return {start, end};
    //     } else if (sum <= target) {
    //         ++start;
    //     } else {
    //         --end;
    //     }
    // }

    // return {};

    unordered_map<int, int> m;
    for (int i = 0; i < n; ++i)
    {
        int comp = target - nums[i];
        if (m.find(comp) != m.end())
        {
            cout << "Indices: " << m[comp] << " and " << i << endl;
            return 0;
        }
        m[nums[i]] = i;
    }

    cout << "No two numbers found that add up to the target." << endl;
    return 0;
}
