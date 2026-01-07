#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
}

class QueueLL{
private:
    Node* front,*rear;
public:
    QueueLL(){
        front==NULL;
        rear==NULL;
    }

    void enqueue(int val){
        Node* newNode = new Node();
        newNode->data=val;
        newNode->next=NULL;
        if(front==NULL) {
            front=newNode;
            rear=newNode;
        }
        rear->next=newNode;
        rear=newNode;
    }

    void dequeue(){
        if(front==NULL) {
            cout<<"Queue is empty"<<endl;
            return -1;
        }
        int val=front->data;
        Node* temp=front;
        front=front->next;
        delete temp;
        if(front==NULL) {
            rear=NULL;
        }
        return val;
    }
};

int main() {
    QueueLL q;
    int choice, val;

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
                cin >> val;
                q.enqueue(val);
                break;
            case 2:
                cout << "Dequeued value: ";
                cout << q.dequeue() << endl;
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