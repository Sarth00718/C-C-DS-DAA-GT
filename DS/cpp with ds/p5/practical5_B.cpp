#include <iostream>
#include <vector>
#include <queue>
#include <map>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {} 
};

class BinaryTree {
public:
    TreeNode* buildtree(vector<int>& preorder, vector<int>& inorder) {
        map<int, int> inmap;
        for (int i = 0; i < inorder.size(); i++) {
            inmap[inorder[i]] = i;
        }
        return buildtree(preorder, 0, preorder.size() - 1, inorder, 0, inorder.size() - 1, inmap);
    }

    void preorderTraversal(TreeNode* node) {
        if (node) {
            cout << node->val << " ";
            preorderTraversal(node->left);
            preorderTraversal(node->right);
        }
    }

    void inorderTraversal(TreeNode* node) {
        if (node) {
            inorderTraversal(node->left);
            cout << node->val << " ";
            inorderTraversal(node->right);
        }
    }

private:
    TreeNode* buildtree(vector<int>& preorder, int prestart, int preend, vector<int>& inorder, int instart, int inend, map<int, int>& inmap) {
        if (prestart > preend || instart > inend) return nullptr;
        TreeNode* root = new TreeNode(preorder[prestart]);
        int inroot = inmap[root->val];
        int numsleft = inroot - instart;
        root->left = buildtree(preorder, prestart + 1, prestart + numsleft, inorder, instart, inroot - 1, inmap);
        root->right = buildtree(preorder, prestart + numsleft + 1, preend, inorder, inroot + 1, inend, inmap);
        return root;
    }
};


int main() {
    int n;
    cout << "Enter the number of nodes: ";
    cin >> n;

    vector<int> preorder(n), inorder(n);
    cout << "Enter the preorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> preorder[i];
    }

    cout << "Enter the inorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> inorder[i];
    }

    BinaryTree tree;
    TreeNode* root = tree.buildtree(preorder, inorder);

    cout << "\nPreorder Traversal: ";
    tree.preorderTraversal(root);
    cout << "\nInorder Traversal: ";
    tree.inorderTraversal(root);

    return 0;
}
