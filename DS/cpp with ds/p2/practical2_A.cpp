#include<iostream>
using namespace std;

struct node {
    int data;
    node* next;
};

node* head = NULL;

void createNode(int data) {
    node* n = new node();
    n->data = data;
    n->next = NULL;
    return n;
}

void insertList() {
    int data;
    cout << "Enter the data to insert: ";
    cin >> data;

    node* newNode = createNode(data);

    if (head == NULL) {
        head = newNode;
    } 
    else {
        node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void deleteNode(){
    int val;
    cout<<"Enter the data which you want to delete: ";
    cin>>val;

    if(head==NULL){
        cout<<"List is empty"<<endl;
        return;
    }

    if(head->data==val){
        node* temp=head;
        head = head->next;
        delete temp;
        cout<<"Node deleted successfully."<<endl;
        return;
    }
    node* temp =head;
    while (temp->next!=NULL) {
        if(temp->next->data==val){
            node* todelete = temp->next;
            temp->next = temp->next->next;
        }
        temp=temp->next;
    }
    cout<<"Node is not found in the list."<<endl;
}

void searchNode(){
    int key;
    cout<<"Enter the data which you want to search:"<<endl;
    cin>>key;

    node* temp = head;
    while (temp != NULL) {
        if (temp->data == key) {
            cout << "Node found in the list." << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Node is not found in the list." << endl;
}

void displayList(){

    if (head == NULL) {
        cout << "List is empty." << endl;
        return;
    }

    node* temp = head;
    while (temp != NULL) {
        cout << temp->data <<"->";
        temp = temp->next;
    }
    cout <<"NULL"<< endl;
}

int main() {
    while (true) {
        cout << "Linked List Operations" << endl;
        cout << "1. Insert a list" << endl; 
        cout << "2. Delete a node" << endl;
        cout << "3. Search for a node" << endl;
        cout << "4. Display the linked list" << endl;
        cout << "5. Exit" << endl;

        int choice;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                insertList();
                break;
            case 2:
                deleteNode();
                break;
            case 3:
                searchNode();
                break;
            case 4:
                displayList();
                break;
            case 5:
                return 0;  
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}