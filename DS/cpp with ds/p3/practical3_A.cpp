#include <iostream>
using namespace std;

int *arr,N,top;

void initializeStack(int capicity) {
    N = capicity;
    top = -1;
    arr = new int[N];
}

void push(int element) {
    if (top == N - 1) {
        cout << "Stack Overflow! Cannot push " << element << endl;
        return;
    }
    top++;
    arr[top] = element;
}

void pop() {
    if (top == -1) {
        cout << "Stack Underflow! Cannot pop" << endl;
        return;
    }
    top--;
}

int peek() {
    if (top == -1) {
        cout << "Stack is empty!" << endl;
        return -1;
    }
    return arr[top];
}

void display() {
    if (top == -1) {
        cout << "Stack is empty!" << endl;
        return;
    }
    cout << "Stack elements: ";
    for (int i = 0; i <= top; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    cout << "Enter the capacity of the stack: ";
    cin >> N;
    initializeStack(N);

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
