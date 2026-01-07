#include <iostream>
using namespace std;

// Node structure
struct Node {
    int data;
    Node* next;
};

// Double Ended Queue class
class Deque {
private:
    Node* front;
    Node* rear;

public:
    Deque() {
        front = nullptr;
        rear = nullptr;
    }

    // Insert element at the front of the queue
    void insertFront(int value) {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = front;
        front = newNode;
        if (rear == nullptr) {
            rear = front;
        }
    }

    // Insert element at the rear of the queue
    void insertRear(int value) {
        Node* newNode = new Node();
        newNode->data = value;
        newNode->next = nullptr;
        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    // Delete element from the front of the queue
    void deleteFront() {
        if (front == nullptr) {
            cout << "Queue is empty. Cannot delete." << endl;
            return;
        }
        Node* temp = front;
        front = front->next;
        delete temp;
        if (front == nullptr) {
            rear = nullptr;
        }
    }

    // Delete element from the rear of the queue
    void deleteRear() {
        if (rear == nullptr) {
            cout << "Queue is empty. Cannot delete." << endl;
            return;
        }
        if (front == rear) {
            delete front;
            front = rear = nullptr;
        } else {
            Node* temp = front;
            while (temp->next != rear) {
                temp = temp->next;
            }
            delete rear;
            rear = temp;
            rear->next = nullptr;
        }
    }

    // Display elements in the queue
    void display() {
        Node* temp = front;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    Deque deque;

    int choice;
    do {
        cout << "1. Insert at front" << endl;
        cout << "2. Insert at rear" << endl;
        cout << "3. Delete from front" << endl;
        cout << "4. Delete from rear" << endl;
        cout << "5. Display" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int value;
                cout << "Enter value to insert at front: ";
                cin >> value;
                deque.insertFront(value);
                break;
            } 
            case 2: {
                int value;
                cout << "Enter value to insert at rear: ";
                cin >> value;
                deque.insertRear(value);
                break;
            }
            case 3: 
                deque.deleteFront();
                break;
            case 4:
                deque.deleteRear();
                break;
            case 5:
                deque.display();
                break;
            case 6:
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);                                                                                       

    return 0;
}