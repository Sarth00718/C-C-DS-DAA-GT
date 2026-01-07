#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// Structure to represent a book
struct Book {
    int id;
    string title;
    string author;
};

// Node structure for AVL tree
struct Node {
    Book data;
    Node* left;
    Node* right;
    int height;
};

// Function to create a new node
Node* createNode(int id, string title, string author) {
    Node* node = new Node;
    node->data.id = id;
    node->data.title = title;
    node->data.author = author;
    node->left = nullptr;
    node->right = nullptr;
    node->height = 1;
    return node;
}

// Get height of a node
int getHeight(Node* node) {
    return node ? node->height : 0;
}

// Get balance factor of a node
int getBalanceFactor(Node* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

// Right rotation
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// Left rotation
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// Insert a book into the AVL tree
Node* insert(Node* node, int id, string title, string author) {
    if (!node) return createNode(id, title, author);

    if (id < node->data.id)
        node->left = insert(node->left, id, title, author);
    else if (id > node->data.id)
        node->right = insert(node->right, id, title, author);
    else
        return node; // Duplicate IDs are not allowed

    node->height = max(getHeight(node->left), getHeight(node->right)) + 1;

    int balance = getBalanceFactor(node);

    if (balance > 1 && id < node->left->data.id)
        return rotateRight(node);

    if (balance < -1 && id > node->right->data.id)
        return rotateLeft(node);

    if (balance > 1 && id > node->left->data.id) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && id < node->right->data.id) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

// Find the node with minimum value
Node* minValueNode(Node* node) {
    Node* current = node;
    while (current->left)
        current = current->left;
    return current;
}

// Delete a book from the AVL tree
Node* deleteNode(Node* root, int id) {
    if (!root) return root;

    if (id < root->data.id)
        root->left = deleteNode(root->left, id);
    else if (id > root->data.id)
        root->right = deleteNode(root->right, id);
    else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;
            if (!temp) {
                temp = root;
                root = nullptr;
            } else
                *root = *temp;
            delete temp;
        } else {
            Node* temp = minValueNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data.id);
        }
    }

    if (!root) return root;

    root->height = max(getHeight(root->left), getHeight(root->right)) + 1;

    int balance = getBalanceFactor(root);

    if (balance > 1 && getBalanceFactor(root->left) >= 0)
        return rotateRight(root);

    if (balance > 1 && getBalanceFactor(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (balance < -1 && getBalanceFactor(root->right) <= 0)
        return rotateLeft(root);

    if (balance < -1 && getBalanceFactor(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

// Search for a book by ID
void searchBook(Node* root, int id) {
    if (!root) {
        cout << "Book with ID " << id << " not found!" << endl;
        return;
    }

    if (id == root->data.id) {
        cout << "Book Found: ID: " << root->data.id << ", Title: " << root->data.title
             << ", Author: " << root->data.author << endl;
    } else if (id < root->data.id) {
        searchBook(root->left, id);
    } else {
        searchBook(root->right, id);
    }
}

// Inorder traversal to display books
void displayBooks(Node* root) {
    if (root) {
        displayBooks(root->left);
        cout << "ID: " << root->data.id << ", Title: " << root->data.title
             << ", Author: " << root->data.author << endl;
        displayBooks(root->right);
    }
}

int main() {
    Node* root = nullptr;
    int choice, id;
    string title, author;

    do {
        cout << "\nLibrary System Menu:\n";
        cout << "1. Add Book\n";
        cout << "2. Delete Book\n";
        cout << "3. Search Book\n";
        cout << "4. Display All Books\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore(); // Clear the input buffer
                cout << "Enter Book Title: ";
                getline(cin, title);
                cout << "Enter Book Author: ";
                getline(cin, author);
                root = insert(root, id, title, author);
                cout << "Book added successfully!" << endl;
                break;

            case 2:
                cout << "Enter Book ID to delete: ";
                cin >> id;
                root = deleteNode(root, id);
                cout << "Book deleted successfully!" << endl;
                break;

            case 3:
                cout << "Enter Book ID to search: ";
                cin >> id;
                searchBook(root, id);
                break;

            case 4:
                cout << "Books in Library:\n";
                displayBooks(root);
                break;

            case 5:
                cout << "Exiting Library System. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 5);

    return 0;
}
