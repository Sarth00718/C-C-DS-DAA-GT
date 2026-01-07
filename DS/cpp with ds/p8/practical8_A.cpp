#include <iostream>
#include <vector>

#define TABLE_SIZE 5

using namespace std;

struct Node {
    int data;
    Node* next;
};

vector<Node*> hashTable(TABLE_SIZE, nullptr);

void initTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = nullptr;
    }
}

int hashFunction(int value) {
    return value % TABLE_SIZE;
}

void insert(int value) {
    int index = hashFunction(value);
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = NULL; 

    if (hashTable[index] == NULL) {
        hashTable[index] = newNode;
    } 
    else {
        Node* temp = hashTable[index];
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void displayTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* temp = hashTable[i];
        cout << "Index " << i << ": ";
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
}

int main() {
    int value;
    initTable();
    for (int i = 0; i < 5; i++) {
        cout << "Enter value " << i + 1 << ": ";
        cin >> value;
        insert(value);
    }
    cout << endl;
    displayTable();
    return 0;
}
