// ============================================================================
// TOPIC 10: GRAPH AND BACKTRACKING ALGORITHM
// ============================================================================

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

// ============================================================================
// PROBLEM 1: Find the Town Judge
// Link: https://leetcode.com/problems/find-the-town-judge/
// ============================================================================

class Solution1 {
public:
    int findJudge(int n, vector<vector<int>>& trust) {
        vector<int> trustCount(n + 1, 0);
        
        for (auto& t : trust) {
            trustCount[t[0]]--;  // Person who trusts someone
            trustCount[t[1]]++;  // Person who is trusted
        }
        
        for (int i = 1; i <= n; i++) {
            if (trustCount[i] == n - 1) {
                return i;
            }
        }
        
        return -1;
    }
};

// ============================================================================
// PROBLEM 2: Course Schedule
// Link: https://leetcode.com/problems/course-schedule/
// ============================================================================

class Solution2 {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses, 0);
        
        // Build graph
        for (auto& pre : prerequisites) {
            graph[pre[1]].push_back(pre[0]);
            indegree[pre[0]]++;
        }
        
        // Kahn's algorithm (Topological Sort)
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        int count = 0;
        while (!q.empty()) {
            int course = q.front();
            q.pop();
            count++;
            
            for (int next : graph[course]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        return count == numCourses;
    }
};

// ============================================================================
// PROBLEM 3: Is Graph Bipartite
// Link: https://leetcode.com/problems/is-graph-bipartite/
// ============================================================================

class Solution3 {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1);
        
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                queue<int> q;
                q.push(i);
                color[i] = 0;
                
                while (!q.empty()) {
                    int node = q.front();
                    q.pop();
                    
                    for (int neighbor : graph[node]) {
                        if (color[neighbor] == -1) {
                            color[neighbor] = 1 - color[node];
                            q.push(neighbor);
                        } else if (color[neighbor] == color[node]) {
                            return false;
                        }
                    }
                }
            }
        }
        
        return true;
    }
};

// ============================================================================
// PROBLEM 4: Number of Provinces
// Link: https://leetcode.com/problems/number-of-provinces/
// ============================================================================

class Solution4 {
private:
    void dfs(int node, vector<vector<int>>& isConnected, vector<bool>& visited) {
        visited[node] = true;
        for (int i = 0; i < isConnected.size(); i++) {
            if (isConnected[node][i] == 1 && !visited[i]) {
                dfs(i, isConnected, visited);
            }
        }
    }
    
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<bool> visited(n, false);
        int provinces = 0;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i, isConnected, visited);
                provinces++;
            }
        }
        
        return provinces;
    }
};

// ============================================================================
// PROBLEM 5: N-Queens (Backtracking)
// Link: https://leetcode.com/problems/n-queens/
// ============================================================================

class Solution5 {
private:
    vector<vector<string>> result;
    
    bool isSafe(vector<string>& board, int row, int col, int n) {
        // Check column
        for (int i = 0; i < row; i++) {
            if (board[i][col] == 'Q') return false;
        }
        
        // Check upper left diagonal
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
            if (board[i][j] == 'Q') return false;
        }
        
        // Check upper right diagonal
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++) {
            if (board[i][j] == 'Q') return false;
        }
        
        return true;
    }
    
    void solve(vector<string>& board, int row, int n) {
        if (row == n) {
            result.push_back(board);
            return;
        }
        
        for (int col = 0; col < n; col++) {
            if (isSafe(board, row, col, n)) {
                board[row][col] = 'Q';
                solve(board, row + 1, n);
                board[row][col] = '.';  // Backtrack
            }
        }
    }
    
public:
    vector<vector<string>> solveNQueens(int n) {
        result.clear();
        vector<string> board(n, string(n, '.'));
        solve(board, 0, n);
        return result;
    }
};

// ============================================================================
// MAIN FUNCTION - Test Cases
// ============================================================================

int main() {
    cout << "=== TOPIC 10: GRAPH AND BACKTRACKING ALGORITHM ===" << endl << endl;
    
    // Test Problem 1
    cout << "Problem 1: Find the Town Judge" << endl;
    Solution1 sol1;
    vector<vector<int>> trust = {{1,3},{1,4},{2,3},{2,4},{4,3}};
    cout << "Town Judge: " << sol1.findJudge(4, trust) << endl << endl;
    
    // Test Problem 2
    cout << "Problem 2: Course Schedule" << endl;
    Solution2 sol2;
    vector<vector<int>> prerequisites = {{1,0},{0,1}};
    cout << "Can Finish: " << (sol2.canFinish(2, prerequisites) ? "true" : "false") << endl << endl;
    
    // Test Problem 3
    cout << "Problem 3: Is Graph Bipartite" << endl;
    Solution3 sol3;
    vector<vector<int>> graph = {{1,3},{0,2},{1,3},{0,2}};
    cout << "Is Bipartite: " << (sol3.isBipartite(graph) ? "true" : "false") << endl << endl;
    
    // Test Problem 4
    cout << "Problem 4: Number of Provinces" << endl;
    Solution4 sol4;
    vector<vector<int>> isConnected = {{1,1,0},{1,1,0},{0,0,1}};
    cout << "Number of Provinces: " << sol4.findCircleNum(isConnected) << endl << endl;
    
    // Test Problem 5
    cout << "Problem 5: N-Queens" << endl;
    Solution5 sol5;
    int n = 4;
    vector<vector<string>> solutions = sol5.solveNQueens(n);
    cout << "Number of solutions for " << n << "-Queens: " << solutions.size() << endl;
    cout << "First solution:" << endl;
    if (!solutions.empty()) {
        for (const string& row : solutions[0]) {
            cout << row << endl;
        }
    }
    
    return 0;
}
