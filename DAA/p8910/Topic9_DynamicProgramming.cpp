// ============================================================================
// TOPIC 9: DYNAMIC PROGRAMMING
// ============================================================================

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// ============================================================================
// PROBLEM 1: Best Time to Buy and Sell Stock
// Link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
// ============================================================================

class Solution1 {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = INT_MAX;
        int maxProfit = 0;
        
        for (int price : prices) {
            minPrice = min(minPrice, price);
            maxProfit = max(maxProfit, price - minPrice);
        }
        
        return maxProfit;
    }
};

// ============================================================================
// PROBLEM 2: Longest Increasing Subsequence
// Link: https://leetcode.com/problems/longest-increasing-subsequence/
// ============================================================================

class Solution2 {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1);
        
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] > nums[j]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
        }
        
        return *max_element(dp.begin(), dp.end());
    }
    
    // Optimized O(n log n) solution using binary search
    int lengthOfLIS_Optimized(vector<int>& nums) {
        vector<int> tails;
        
        for (int num : nums) {
            auto it = lower_bound(tails.begin(), tails.end(), num);
            if (it == tails.end()) {
                tails.push_back(num);
            } else {
                *it = num;
            }
        }
        
        return tails.size();
    }
};

// ============================================================================
// PROBLEM 3: Edit Distance
// Link: https://leetcode.com/problems/edit-distance/
// ============================================================================

class Solution3 {
public:
    int minDistance(string word1, string word2) {
        int m = word1.length();
        int n = word2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
        
        // Initialize base cases
        for (int i = 0; i <= m; i++) {
            dp[i][0] = i;
        }
        for (int j = 0; j <= n; j++) {
            dp[0][j] = j;
        }
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i-1] == word2[j-1]) {
                    dp[i][j] = dp[i-1][j-1];
                } else {
                    dp[i][j] = 1 + min({
                        dp[i-1][j],     // Delete
                        dp[i][j-1],     // Insert
                        dp[i-1][j-1]    // Replace
                    });
                }
            }
        }
        
        return dp[m][n];
    }
};

// ============================================================================
// PROBLEM 4: Matrix Chain Multiplication
// Link: https://www.geeksforgeeks.org/matrix-chain-multiplication-dp-8/
// ============================================================================

class Solution4 {
public:
    int matrixMultiplication(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        
        // l is chain length
        for (int l = 2; l < n; l++) {
            for (int i = 1; i < n - l + 1; i++) {
                int j = i + l - 1;
                dp[i][j] = INT_MAX;
                
                for (int k = i; k < j; k++) {
                    int cost = dp[i][k] + dp[k+1][j] + 
                              arr[i-1] * arr[k] * arr[j];
                    dp[i][j] = min(dp[i][j], cost);
                }
            }
        }
        
        return dp[1][n-1];
    }
    
    // Recursive with memoization approach
    int matrixMultiplicationMemo(vector<int>& arr, int i, int j, 
                                  vector<vector<int>>& memo) {
        if (i == j) return 0;
        
        if (memo[i][j] != -1) return memo[i][j];
        
        int minCost = INT_MAX;
        for (int k = i; k < j; k++) {
            int cost = matrixMultiplicationMemo(arr, i, k, memo) +
                      matrixMultiplicationMemo(arr, k+1, j, memo) +
                      arr[i-1] * arr[k] * arr[j];
            minCost = min(minCost, cost);
        }
        
        return memo[i][j] = minCost;
    }
    
    int matrixMultiplicationWrapper(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> memo(n, vector<int>(n, -1));
        return matrixMultiplicationMemo(arr, 1, n-1, memo);
    }
};

// ============================================================================
// PROBLEM 5: Coin Change II
// Link: https://leetcode.com/problems/coin-change-ii/
// ============================================================================

class Solution5 {
public:
    int change(int amount, vector<int>& coins) {
        vector<int> dp(amount + 1, 0);
        dp[0] = 1;
        
        for (int coin : coins) {
            for (int i = coin; i <= amount; i++) {
                dp[i] += dp[i - coin];
            }
        }
        
        return dp[amount];
    }
    
    // 2D DP approach for better understanding
    int change2D(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> dp(n + 1, vector<int>(amount + 1, 0));
        
        // Base case: one way to make amount 0
        for (int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }
        
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= amount; j++) {
                // Don't use current coin
                dp[i][j] = dp[i-1][j];
                
                // Use current coin if possible
                if (j >= coins[i-1]) {
                    dp[i][j] += dp[i][j - coins[i-1]];
                }
            }
        }
        
        return dp[n][amount];
    }
};

// ============================================================================
// MAIN FUNCTION - Test Cases
// ============================================================================

int main() {
    cout << "=== TOPIC 9: DYNAMIC PROGRAMMING ===" << endl << endl;
    
    // Test Problem 1
    cout << "Problem 1: Best Time to Buy and Sell Stock" << endl;
    Solution1 sol1;
    vector<int> prices = {7,1,5,3,6,4};
    cout << "Prices: [7,1,5,3,6,4]" << endl;
    cout << "Max Profit: " << sol1.maxProfit(prices) << endl << endl;
    
    // Test Problem 2
    cout << "Problem 2: Longest Increasing Subsequence" << endl;
    Solution2 sol2;
    vector<int> nums = {10,9,2,5,3,7,101,18};
    cout << "Array: [10,9,2,5,3,7,101,18]" << endl;
    cout << "LIS Length: " << sol2.lengthOfLIS(nums) << endl;
    cout << "LIS Length (Optimized): " << sol2.lengthOfLIS_Optimized(nums) << endl << endl;
    
    // Test Problem 3
    cout << "Problem 3: Edit Distance" << endl;
    Solution3 sol3;
    string word1 = "horse", word2 = "ros";
    cout << "Word1: " << word1 << ", Word2: " << word2 << endl;
    cout << "Min Operations: " << sol3.minDistance(word1, word2) << endl << endl;
    
    // Test Problem 4
    cout << "Problem 4: Matrix Chain Multiplication" << endl;
    Solution4 sol4;
    vector<int> arr = {40, 20, 30, 10, 30};
    cout << "Dimensions: [40, 20, 30, 10, 30]" << endl;
    cout << "Min Multiplications: " << sol4.matrixMultiplication(arr) << endl;
    cout << "Min Multiplications (Memo): " << sol4.matrixMultiplicationWrapper(arr) << endl << endl;
    
    // Test Problem 5
    cout << "Problem 5: Coin Change II" << endl;
    Solution5 sol5;
    int amount = 5;
    vector<int> coins = {1, 2, 5};
    cout << "Amount: " << amount << ", Coins: [1,2,5]" << endl;
    cout << "Number of Ways: " << sol5.change(amount, coins) << endl;
    cout << "Number of Ways (2D): " << sol5.change2D(amount, coins) << endl;
    
    return 0;
}
