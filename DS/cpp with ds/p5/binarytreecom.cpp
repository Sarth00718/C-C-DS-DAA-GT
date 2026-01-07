#include <iostream>
using namespace std;

// Definition of a TreeNode
struct TreeNode {
    int value;  // Value of the node, either 0 or 1 (for binary representation)
    TreeNode* left;
    TreeNode* right;

    // Constructor
    TreeNode(int val) : value(val), left(nullptr), right(nullptr) {}
};

// Function to create a binary tree based on user input
TreeNode* createTree() {
    int val;
    cout << "Enter node value (0 or 1, or -1 for no node): ";
    cin >> val;

    // If the user enters -1, return nullptr (no node)
    if (val == -1) {
        return nullptr;
    }

    // Create the current node
    TreeNode* root = new TreeNode(val);

    // Recursively create the left and right subtrees
    cout << "Enter left child of " << val << ":\n";
    root->left = createTree();

    cout << "Enter right child of " << val << ":\n";
    root->right = createTree();

    return root;
}

// Function to check if two binary trees (binary numbers) are identical
bool areIdentical(TreeNode* root1, TreeNode* root2) {
    // Both trees are empty (base case for identical structure)
    if (root1 == nullptr && root2 == nullptr) {
        return true;
    }

    // One tree is empty, and the other is not (structure mismatch)
    if (root1 == nullptr || root2 == nullptr) {
        return false;
    }

    // Check current node values and recursively check left and right subtrees
    return (root1->value == root2->value) &&        // Check current node value
           areIdentical(root1->left, root2->left) && // Check left subtree
           areIdentical(root1->right, root2->right); // Check right subtree
}

int main() {
    cout << "Create first binary tree:\n";
    TreeNode* root1 = createTree();

    cout << "Create second binary tree:\n";
    TreeNode* root2 = createTree();

    // Check if the two binary representations are identical
    if (areIdentical(root1, root2)) {
        cout << "The two binary representations are identical." << endl;
    } else {
        cout << "The two binary representations are not identical." << endl;
    }

    return 0;
}
