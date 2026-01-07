#include <iostream>
using namespace std;

class RedBlackTree
{
private:
    static const bool RED = true;
    static const bool BLACK = false;

    struct Node
    {
        int data;
        Node *left, *right, *parent;
        bool color;
        Node(int data)
        {
            this->data = data;
            left = right = parent = nullptr;
            color = RED;
        }
    };

    Node *root;

    void rotateLeft(Node *x)
    {
        Node *y = x->right;
        x->right = y->left;
        if (y->left != nullptr)
            y->left->parent = x;

        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    void rotateRight(Node *x)
    {
        Node *y = x->left;
        x->left = y->right;
        if (y->right != nullptr)
            y->right->parent = x;

        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->right)
            x->parent->right = y;
        else
            x->parent->left = y;

        y->right = x;
        x->parent = y;
    }

    void fixViolation(Node *z)
    {
        while (z->parent != nullptr && z->parent->color == RED)
        {
            if (z->parent == z->parent->parent->left)
            {
                Node *y = z->parent->parent->right; // uncle
                if (y != nullptr && y->color == RED)
                {
                    // Case 1: Recoloring
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                }
                else
                {
                    // Case 2 & 3: Rotations
                    if (z == z->parent->right)
                    {
                        z = z->parent;
                        rotateLeft(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateRight(z->parent->parent);
                }
            }
            else
            {
                Node *y = z->parent->parent->left; // uncle
                if (y != nullptr && y->color == RED)
                {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                }
                else
                {
                    if (z == z->parent->left)
                    {
                        z = z->parent;
                        rotateRight(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotateLeft(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void inorder(Node *node)
    {
        if (node != nullptr)
        {
            inorder(node->left);
            cout << node->data << (node->color == RED ? "R " : "B ");
            inorder(node->right);
        }
    }

public:
    RedBlackTree()
    {
        root = nullptr;
    }

    void insert(int data)
    {
        Node *newNode = new Node(data);
        Node *y = nullptr;
        Node *x = root;

        while (x != nullptr)
        {
            y = x;
            if (newNode->data < x->data)
                x = x->left;
            else
                x = x->right;
        }

        newNode->parent = y;
        if (y == nullptr)
            root = newNode;
        else if (newNode->data < y->data)
            y->left = newNode;
        else
            y->right = newNode;

        fixViolation(newNode);
    }

    void display()
    {
        if (root == nullptr)
            cout << "Tree is empty.\n";
        else
        {
            cout << "Inorder Traversal (R=Red, B=Black): ";
            inorder(root);
            cout << endl;
        }
    }
};

int main()
{
    RedBlackTree tree;
    int choice, data;

    do
    {
        cout << "\n----------------------------- Red-Black Tree Menu------------------------------\n";
        cout << "1. Insert Node\n";
        cout << "2. Display Tree (Inorder)\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter data to insert: ";
            cin >> data;
            tree.insert(data);
            cout << "Node inserted successfully!\n";
            tree.display();
            break;

        case 2:
            tree.display();
            break;

        case 3:
            cout << "Exiting\n";
            break;

        default:
            cout << "Invalid\n";
        }
    } while (choice != 3);

    return 0;
}
