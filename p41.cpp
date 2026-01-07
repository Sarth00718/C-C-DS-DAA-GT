#include <iostream> 
using namespace std;

class QueueArray {
private:
    int arr[5];
    int front, rear, capacity;

public:
    QueueArray(int capacity) {
        this->capacity = capacity;
        front = rear = 0;
    }

    void enqueue(int value) {
        if ((rear + 1) % capacity == front) {
            cout << "Queue is full. Cannot enqueue " << value << endl;
            return;
        }
        arr[rear] = value;
        rear = (rear + 1) % capacity;
    }

    int dequeue() {
        if (front == rear) {
            cout << "Queue is empty. Cannot dequeue." << endl;
            return -1;
        }
        int value = arr[front];
        front = (front + 1) % capacity;
        return value;
    }

    void display() {
        int i = front;
        while (i != rear) {
            cout << arr[i] << " ";
            i = (i + 1) % capacity;
        }
        cout << endl;
    }
};

int main() {
    QueueArray q(5);
    int choice, value;

    while (true) {
        cout << "Queue Operations:" << endl;
        cout << "1. Enqueue" << endl;
        cout << "2. Dequeue" << endl;
        cout << "3. Display" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter the value to enqueue: ";
                cin >> value;
                q.enqueue(value);
                break;
            case 2:
                cout << "Dequeued value: " << q.dequeue() << endl;
                break;
            case 3:
                cout << "Queue elements: ";
                q.display();
                break;
            case 4:
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}