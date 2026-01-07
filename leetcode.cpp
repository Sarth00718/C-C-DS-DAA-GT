/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    long long MOD = 1e9 + 7;
    long long ans = 0;

    long long computeTotalSum(TreeNode* node) {
        if (!node) return 0;
        return node->val + computeTotalSum(node->left) + computeTotalSum(node->right);
    }

    int maxProduct(TreeNode* root) {
        long long totalSum = computeTotalSum(root);

        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* current = q.front();
            q.pop();

            if(!current) continue;
            long long sub = (totalSum - current->val) * current->val;
            ans = max(ans, sub);

            if(current->left) {
                q.push(current->left);
            }
            if(current->right) {
                q.push(current->right);
            }
        }

        return ans % MOD;
    }
};