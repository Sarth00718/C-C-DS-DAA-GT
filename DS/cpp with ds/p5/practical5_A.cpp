#include <iostream>
#include <queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* createTree() {
    int val;
    cout << "Enter root node value (-1 for no node): ";
    cin >> val;

    if (val == -1) {
        return NULL;
    }

    TreeNode* root = new  TreeNode(val);

    cout<<"Enter the left val of"<<val<<":\n";
    root->left = createTree();
    cout<<"Enter the right val of"<<val<<":\n";
    root->right = createTree();
    return root;
}

void preorderTraversal(TreeNode* node) {
    if (node) {
        cout << node->val << " ";
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
}

void inorderTraversal(TreeNode* node) {
    xif (node) {
        inorderTraversal(node->left);
        cout << node->val << " ";
        inorderTraversal(node->right);
    }
}

void postorderTraversal(TreeNode* node) {
    if (node) {
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        cout << node->val << " ";
    }
}

void levelorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();
        cout << node->val << " ";

        if (node->left != NULL)
            q.push(node->left);
        if (node->right != NULL)
            q.push(node->right);
    }
}

int main() {
    TreeNode* root = createTree();

    cout << "Levelorder Traversal: ";
    levelorderTraversal(root);

    cout << "\nPreorder Traversal: ";
    preorderTraversal(root);

    cout << "\nInorder Traversal: ";
    inorderTraversal(root);

    cout << "\nPostorder Traversal: ";
    postorderTraversal(root);

    return 0;
}
