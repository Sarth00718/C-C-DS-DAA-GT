#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key, degree;
    Node* parent;
    Node* child;
    Node* sibling;

    Node(int k) {
        key = k;
        degree = 0;
        parent = child = sibling = nullptr;
    }
};

struct BinomialHeap {
    Node* head;

    BinomialHeap() { head = nullptr; }

    // Link two binomial trees
    Node* mergeTrees(Node* b1, Node* b2) {
        if (b1->key > b2->key) swap(b1, b2);
        b2->parent = b1;
        b2->sibling = b1->child;
        b1->child = b2;
        b1->degree++;
        return b1;
    }

    // Merge root lists
    Node* mergeHeaps(Node* h1, Node* h2) {
        if (!h1) return h2;
        if (!h2) return h1;

        Node* head;
        Node* tail;
        Node* next1 = h1;
        Node* next2 = h2;

        if (h1->degree <= h2->degree) {
            head = h1;
            next1 = next1->sibling;
        } else {
            head = h2;
            next2 = next2->sibling;
        }
        tail = head;

        while (next1 && next2) {
            if (next1->degree <= next2->degree) {
                tail->sibling = next1;
                next1 = next1->sibling;
            } else {
                tail->sibling = next2;
                next2 = next2->sibling;
            }
            tail = tail->sibling;
        }
        tail->sibling = (next1 ? next1 : next2);
        return head;
    }

    // Union operation
    Node* unionHeaps(Node* h1, Node* h2) {
        Node* newHead = mergeHeaps(h1, h2);
        if (!newHead) return nullptr;

        Node* prev = nullptr;
        Node* curr = newHead;
        Node* next = curr->sibling;

        while (next) {
            if ((curr->degree != next->degree) ||
                (next->sibling && next->sibling->degree == curr->degree)) {
                prev = curr;
                curr = next;
            } else {
                if (curr->key <= next->key) {
                    curr->sibling = next->sibling;
                    curr = mergeTrees(curr, next);
                } else {
                    if (!prev) newHead = next;
                    else prev->sibling = next;
                    curr = mergeTrees(next, curr);
                }
            }
            next = curr->sibling;
        }
        return newHead;
    }

    void insert(int key) {
        Node* newNode = new Node(key);
        head = unionHeaps(head, newNode);
    }

    int getMin() {
        if (!head) throw runtime_error("Heap is empty");
        Node* minNode = head;
        Node* next = head->sibling;
        while (next) {
            if (next->key < minNode->key)
                minNode = next;
            next = next->sibling;
        }
        return minNode->key;
    }

    int extractMin() {
        if (!head) throw runtime_error("Heap is empty");

        Node* minNode = head;
        Node* prevMin = nullptr;
        Node* curr = head;
        Node* prev = nullptr;

        while (curr) {
            if (curr->key < minNode->key) {
                minNode = curr;
                prevMin = prev;
            }
            prev = curr;
            curr = curr->sibling;
        }

        if (!prevMin) head = minNode->sibling;
        else prevMin->sibling = minNode->sibling;

        Node* child = minNode->child;
        Node* revChild = nullptr;
        while (child) {
            Node* nextChild = child->sibling;
            child->sibling = revChild;
            child->parent = nullptr;
            revChild = child;
            child = nextChild;
        }

        head = unionHeaps(head, revChild);
        int minVal = minNode->key;
        delete minNode;
        return minVal;
    }

    void decreaseKey(Node* node, int newKey) {
        if (newKey > node->key)
            throw runtime_error("New key is greater than current key");
        node->key = newKey;
        Node* curr = node;
        Node* parent = node->parent;

        while (parent && curr->key < parent->key) {
            swap(curr->key, parent->key);
            curr = parent;
            parent = curr->parent;
        }
    }

    void deleteNode(Node* node) {
        decreaseKey(node, INT_MIN);
        extractMin();
    }

    void printHeap() {
        cout << "Heap: ";
        printTree(head);
        cout << "\n";
    }

    void printTree(Node* node) {
        while (node) {
            cout << node->key << " ";
            if (node->child) {
                cout << "[";
                printTree(node->child);
                cout << "] ";
            }
            node = node->sibling;
        }
    }

    Node* findNode(Node* node, int key) {
        if (!node) return nullptr;
        if (node->key == key) return node;
        Node* found = findNode(node->child, key);
        if (found) return found;
        return findNode(node->sibling, key);
    }

    Node* find(int key) {
        return findNode(head, key);
    }
};

int main() {
    BinomialHeap heap1, heap2;
    while (true) {
        cout << "\n--- Binomial Heap Menu ---\n";
        cout << "1. Insert (Heap 1)\n";
        cout << "2. Insert (Heap 2)\n";
        cout << "3. Get Min (Heap 1)\n";
        cout << "4. Extract Min (Heap 1)\n";
        cout << "5. Decrease Key (Heap 1)\n";
        cout << "6. Delete Node (Heap 1)\n";
        cout << "7. Print Heap 1\n";
        cout << "8. Union (Heap1 + Heap2)\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        int choice; cin >> choice;

        switch (choice) {
            case 1: {
                int x; cout << "Enter key: "; cin >> x;
                heap1.insert(x);
                break;
            }
            case 2: {
                int x; cout << "Enter key: "; cin >> x;
                heap2.insert(x);
                break;
            }
            case 3:
                try {
                    cout << "Min in Heap1: " << heap1.getMin() << "\n";
                } catch (...) { cout << "Heap 1 is empty!\n"; }
                break;
            case 4:
                try {
                    cout << "Extracted Min: " << heap1.extractMin() << "\n";
                } catch (...) { cout << "Heap 1 is empty!\n"; }
                break;
            case 5: {
                int oldVal, newVal;
                cout << "Enter node value to decrease: "; cin >> oldVal;
                cout << "Enter new value: "; cin >> newVal;
                Node* node = heap1.find(oldVal);
                if (node) {
                    heap1.decreaseKey(node, newVal);
                    cout << "Key decreased.\n";
                } else cout << "Node not found.\n";
                break;
            }
            case 6: {
                int val; cout << "Enter node value to delete: "; cin >> val;
                Node* delNode = heap1.find(val);
                if (delNode) {
                    heap1.deleteNode(delNode);
                    cout << "Node deleted.\n";
                } else cout << "Node not found.\n";
                break;
            }
            case 7:
                heap1.printHeap();
                break;
            case 8:
                heap1.head = heap1.unionHeaps(heap1.head, heap2.head);
                heap2.head = nullptr;
                cout << "Union performed. Heap1 now contains both.\n";
                heap1.printHeap();
                break;
            case 9:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
