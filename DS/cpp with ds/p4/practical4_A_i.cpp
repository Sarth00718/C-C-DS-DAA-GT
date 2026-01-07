#include <iostream>
using namespace std;

int front = 0, rear = 0, size = 0, N;
char *queue;

void initializeQueue(int capacity) {
    N = capacity;
    front = rear = size = 0;
    queue = new char[N];
    for (int i = 0; i < N; i++)
        queue[i] = '_'; 
}

void enqueue(char item) {
    if (size == N) {
        cout << "Queue is full\n";
        return;
    }
    queue[rear] = item;
    rear = (rear + 1) % N;
    size++;
}

void dequeue() {
    if (size == 0) {
        cout << "Queue is empty\n";
        return;
    }
    queue[front] = '_'; 
    front = (front + 1) % N;
    size--;
}

void display() {
    for (int i = 0; i < N; i++) {
        cout << queue[i] << " ";
    }
    cout << endl;
}

void freeQueue() {
    delete[] queue;
}

int main() {
    cout << "Enter capacity of the queue: ";
    cin >> N;

    initializeQueue(N);

    int choice;
    char item;
    do {
        cout << "1. Enqueue\n2. Dequeue\n3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter item to enqueue: ";
            cin >> item;
            enqueue(item);
            display();
            break;
        case 2:
            dequeue();
            display();
            break;
        case 3:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice, try again\n";
        }
    } while (choice != 3);

    freeQueue(); 
    return 0;
}

