#include <iostream>
#include <map>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* buildTreeHelper(int* preorder, int prestart, int preend, int* inorder, int instart, int inend, map<int, int>& inmap) {
    if (prestart > preend || instart > inend) return nullptr;

    TreeNode* root = new TreeNode(preorder[prestart]);
    int inroot = inmap[root->val];
    int numsleft = inroot - instart;

    root->left = buildTreeHelper(preorder, prestart + 1, prestart + numsleft, 
                                inorder, instart, inroot - 1, inmap);
    root->right = buildTreeHelper(preorder, prestart + numsleft + 1, preend, 
                                inorder, inroot + 1, inend, inmap);

    return root;
}

TreeNode* buildTree(int* preorder, int* inorder, int n) {
    map<int, int> inmap;
    for (int i = 0; i < n; i++) {
        inmap[inorder[i]] = i;
    }
    return buildTreeHelper(preorder, 0, n - 1, inorder, 0, n - 1, inmap);
}

// Function for preorder traversal
void preorderTraversal(TreeNode* node) {
    if (node) {
        cout << node->val << " ";
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
}

// Function for inorder traversal
void inorderTraversal(TreeNode* node) {
    if (node) {
        inorderTraversal(node->left);
        cout << node->val << " ";
        inorderTraversal(node->right);
    }
}

int main() {
    int n;
    cout << "Enter the number of nodes: ";
    cin >> n;

    int* preorder = new int[n];
    int* inorder = new int[n];

    cout << "Enter the preorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> preorder[i];
    }

    cout << "Enter the inorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> inorder[i];
    }

    TreeNode* root = buildTree(preorder, inorder, n);

    cout << "\nPreorder Traversal: ";
    preorderTraversal(root);
    cout << "\nInorder Traversal: ";
    inorderTraversal(root);

    delete[] preorder;
    delete[] inorder;

    return 0;
}
