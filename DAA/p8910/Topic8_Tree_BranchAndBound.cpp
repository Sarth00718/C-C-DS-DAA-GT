// ============================================================================
// TOPIC 8: TREE AND BRANCH & BOUND ALGORITHM
// ============================================================================

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

// ============================================================================
// PROBLEM 1: Count Nodes With the Highest Score
// Link: https://leetcode.com/problems/count-nodes-with-the-highest-score/
// ============================================================================

class Solution1 {
public:
    int countHighestScoreNodes(vector<int>& parents) {
        int n = parents.size();
        vector<vector<int>> children(n);
        
        // Build adjacency list
        for (int i = 1; i < n; i++) {
            children[parents[i]].push_back(i);
        }
        
        long long maxScore = 0;
        int count = 0;
        
        // DFS to calculate subtree sizes
        function<int(int)> dfs = [&](int node) -> int {
            int size = 1;
            long long score = 1;
            
            for (int child : children[node]) {
                int childSize = dfs(child);
                size += childSize;
                score *= childSize;
            }
            
            // Calculate score for removing this node
            int remaining = n - size;
            if (remaining > 0) {
                score *= remaining;
            }
            
            if (score > maxScore) {
                maxScore = score;
                count = 1;
            } else if (score == maxScore) {
                count++;
            }
            
            return size;
        };
        
        dfs(0);
        return count;
    }
};

// ============================================================================
// PROBLEM 2: Reachable Nodes With Restrictions
// Link: https://leetcode.com/problems/reachable-nodes-with-restrictions/
// ============================================================================

class Solution2 {
public:
    int reachableNodes(int n, vector<vector<int>>& edges, vector<int>& restricted) {
        vector<vector<int>> graph(n);
        unordered_set<int> restrictedSet(restricted.begin(), restricted.end());
        
        // Build adjacency list
        for (auto& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }
        
        // BFS from node 0
        queue<int> q;
        vector<bool> visited(n, false);
        q.push(0);
        visited[0] = true;
        int count = 0;
        
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            count++;
            
            for (int neighbor : graph[node]) {
                if (!visited[neighbor] && restrictedSet.find(neighbor) == restrictedSet.end()) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        
        return count;
    }
};

// ============================================================================
// PROBLEM 3: Binary Tree Maximum Path Sum
// Link: https://leetcode.com/problems/binary-tree-maximum-path-sum/
// ============================================================================

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution3 {
private:
    int maxSum;
    
    int maxPathDown(TreeNode* node) {
        if (!node) return 0;
        
        int left = max(0, maxPathDown(node->left));
        int right = max(0, maxPathDown(node->right));
        
        // Update maxSum if path through current node is better
        maxSum = max(maxSum, left + right + node->val);
        
        // Return max path going down
        return max(left, right) + node->val;
    }
    
public:
    int maxPathSum(TreeNode* root) {
        maxSum = INT_MIN;
        maxPathDown(root);
        return maxSum;
    }
};

// ============================================================================
// PROBLEM 4: Maximum Score Words Formed by Letters (Branch and Bound)
// Link: https://leetcode.com/problems/maximum-score-words-formed-by-letters/
// ============================================================================

class Solution4 {
private:
    int maxScore;
    
    bool canFormWord(const string& word, vector<int>& available) {
        vector<int> temp = available;
        for (char c : word) {
            if (--temp[c - 'a'] < 0) return false;
        }
        return true;
    }
    
    int getWordScore(const string& word, vector<int>& score) {
        int total = 0;
        for (char c : word) {
            total += score[c - 'a'];
        }
        return total;
    }
    
    void backtrack(vector<string>& words, vector<int>& available, 
                   vector<int>& score, int index, int currentScore) {
        maxScore = max(maxScore, currentScore);
        
        if (index == words.size()) return;
        
        // Branch and Bound: Try including current word
        for (int i = index; i < words.size(); i++) {
            if (canFormWord(words[i], available)) {
                // Use the word
                for (char c : words[i]) {
                    available[c - 'a']--;
                }
                
                backtrack(words, available, score, i + 1, 
                         currentScore + getWordScore(words[i], score));
                
                // Backtrack
                for (char c : words[i]) {
                    available[c - 'a']++;
                }
            }
        }
    }
    
public:
    int maxScoreWords(vector<string>& words, vector<char>& letters, vector<int>& score) {
        vector<int> available(26, 0);
        for (char c : letters) {
            available[c - 'a']++;
        }
        
        maxScore = 0;
        backtrack(words, available, score, 0, 0);
        return maxScore;
    }
};

// ============================================================================
// MAIN FUNCTION - Test Cases
// ============================================================================

int main() {
    cout << "=== TOPIC 8: TREE AND BRANCH & BOUND ALGORITHM ===" << endl << endl;
    
    // Test Problem 1
    cout << "Problem 1: Count Nodes With the Highest Score" << endl;
    Solution1 sol1;
    vector<int> parents = {-1, 2, 0, 2, 0};
    cout << "Result: " << sol1.countHighestScoreNodes(parents) << endl << endl;
    
    // Test Problem 2
    cout << "Problem 2: Reachable Nodes With Restrictions" << endl;
    Solution2 sol2;
    vector<vector<int>> edges = {{0,1},{1,2},{3,1},{4,0},{0,5},{5,6}};
    vector<int> restricted = {4,5};
    cout << "Result: " << sol2.reachableNodes(7, edges, restricted) << endl << endl;
    
    // Test Problem 3
    cout << "Problem 3: Binary Tree Maximum Path Sum" << endl;
    Solution3 sol3;
    TreeNode* root = new TreeNode(-10);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    cout << "Result: " << sol3.maxPathSum(root) << endl << endl;
    
    // Test Problem 4
    cout << "Problem 4: Maximum Score Words Formed by Letters" << endl;
    Solution4 sol4;
    vector<string> words = {"dog","cat","dad","good"};
    vector<char> letters = {'a','a','c','d','d','d','g','o','o'};
    vector<int> score = {1,0,9,5,0,0,3,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0};
    cout << "Result: " << sol4.maxScoreWords(words, letters, score) << endl;
    
    return 0;
}
