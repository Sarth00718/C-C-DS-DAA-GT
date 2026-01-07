#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* front = NULL;
Node* rear = NULL;

void insertFront(int val) {
    Node* newNode = new Node();
    newNode->data = val;
    newNode->next = front;
    front = newNode;
    if (rear == NULL) {
        rear = front;
    }
}

void insertRear(int val) {
    Node* newNode = new Node();
    newNode->data = val;
    newNode->next = NULL;
    if (front == NULL) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
}

void deleteFront() {
    if (front == NULL) {
        cout << "Queue is empty" << endl;
        return;
    }
    Node* temp = front;
    front = front->next;
    delete temp;
    if (front == NULL) {
        rear = NULL;
    }
}

void deleteRear() {
    if (front == NULL) {
        cout << "Queue is empty" << endl;
        return;
    }
    if (front == rear) {
        delete front;
        front = rear = NULL;
        return;
    }
    Node* temp = front;
    while (temp->next != rear) {
        temp = temp->next;
    }
    delete rear;
    rear = temp;
    rear->next = NULL;
}

void display() {
    Node* temp = front;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int main() {
    int choice, val;

    while (true) {
        cout << "Deque Operations\n";
        cout << "1. Insert at front" << endl;
        cout << "2. Insert at rear" << endl;
        cout << "3. Delete from front" << endl;
        cout << "4. Delete from rear" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "Enter value to insert at front: ";
                cin >> val;
                insertFront(val);
                display();
                break;
            }
            case 2: {
                cout << "Enter value to insert at rear: ";
                cin >> val;
                insertRear(val);
                display();
                break;
            }
            case 3:
                deleteFront();
                display();
                break;
            case 4:
                deleteRear();
                display();
                break;
            case 5:
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}
