#include <iostream>

using namespace std;

struct Node {
    int data;
    struct Node* next;
};

struct Node* top = nullptr;

void push(int element) {
    struct Node* newNode = new Node;
    newNode->data = element;
    newNode->next = top;
    top = newNode;
}

void pop() {
    if (top == nullptr) {
        cout << "Stack Underflow! Cannot pop" << endl;
        return;
    }
    struct Node* temp = top;
    top = top->next;
    delete temp;
}

int peek() {
    if (top == nullptr) {
        cout << "Stack is empty!" << endl;
        return -1;
    }
    return top->data;
}

bool isEmpty() {
    return top == nullptr;
}

void display() {
    if (top == nullptr) {
        cout << "Stack is empty!" << endl;
        return;
    }

    cout << "Stack elements: ";
    struct Node* temp = top;
    while (temp != nullptr) {
        cout << temp->data << " ";
        temp = temp->next;  
    }
    cout << endl;
}

int main() {
    while (true) {
        cout << "Stack Operations:" << endl;
        cout << "1. Push" << endl;
        cout << "2. Pop" << endl;
        cout << "3. Peek" << endl;
        cout << "4. Display" << endl;
        cout << "5. Exit" << endl;

        int choice;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int element;
                cout << "Enter the element to push: ";
                cin >> element;
                push(element);
                break;
            }
            case 2:
                pop();
                break;
            case 3:
                cout << "Peek: " << peek() << endl;
                break;
            case 4:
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