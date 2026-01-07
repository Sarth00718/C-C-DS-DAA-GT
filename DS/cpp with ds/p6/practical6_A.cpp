#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Node{
    string name;
    string phno;
    Node *left;
    Node *right;
};

Node *createnode(string name, string phno){
    Node *newnode = new Node();
    newnode->name = name;
    newnode->phno = phno;
    newnode->left = newnode->right = NULL;
    return newnode;
}

void printTableHeader(){
    cout << left << setw(20) << "Name" << setw(20) << "Phone Number" << endl;
    cout << "---------------------------------------------" << endl;
}

void printEntry(string name, string phoneNumber){
    cout << left << setw(20) << name << setw(20) << phoneNumber << endl;
}

void printTree(Node *root){
    if (root != NULL){
        printTree(root->left);
        printEntry(root->name, root->phno);
        printTree(root->right);
    }
}

Node* insert(Node* root , string name , string phno){
    if (root == NULL) {
        root = createnode(name,phno);
        cout << "\nInserting '" << name << "' with phone number '" << phno << "'\n";
        printTableHeader();
        printTree(root);
        return root;
    }
    if(name < root->name){
        root->left = insert(root->left, name, phno);
    }
    else if(name > root->name){
        root->right = insert(root->right, name, phno);
    }
    else {
        root->phno=phno;
    }
    cout << "\nInserting '" << name << "' with phone number '" << phno << "'\n";
    printTableHeader();
    printTree(root);
    return root;
}

Node* remove(Node* root, string name) {
    if(root==NULL){
        return root;
    }
    if(name < root->name) {
        root->left = remove(root->left,name);
    }
    else if(name > root->name) {
        root->right = remove(root->right,name);
    }
    else {
        //case 1 no child
        if(root->left==NULL && root->right==NULL) { 
            delete root;
            root = NULL;
        }
        //case 2 one child
        else if(root->left==NULL) {
            Node* temp = root;
            root = root->right;
            delete temp;
        }
        else if(root->right==NULL) {
            Node* temp = root;
            root = root->left;
            delete temp;
        }
        //case 3 two children
        else {
            Node* temp = root->right;
            while(temp->left!=NULL){
                temp = temp->left;
            }
            root->name=temp->name;
            root->phno=temp->phno;
            root->right=remove(root->right,temp->name);
        }
    }
    cout << "\nRemoving '" << name << "'\n";
    printTableHeader();
    printTree(root);
    return root;
}

string search(Node* root,string name) {
    if(root==NULL){
        return "";
    }
    if(name < root->name) {
        return search(root->left,name);
    }
    else if(name > root->name) {
        return search(root->right,name);
    }
    else {
        return root->phno;
    }
}

void Ascending(Node* root) {
    if (root != NULL) {
        Ascending(root->left);
        printEntry(root->name,root->phno);
        Ascending(root->right);
    }
}

void Descending(Node* root) {
    if (root != NULL) {
        Descending(root->right);
        printEntry(root->name,root->phno);
        Descending(root->left);
    }
}

int main(){
    Node *root = NULL;
    while (true){
        cout << "\n|-----------Phone Book Dictionary-----------|\n"; 
        cout << "1. Add new entry\n";
        cout << "2. Remove entry\n";
        cout << "3. Search phone number\n";
        cout << "4. List all entries in ascending order of name\n";
        cout << "5. List all entries in descending order of name\n";
        cout << "6. Exit\n";

        int choce;
        cin >> choce;

        switch (choce){
        case 1:{
            string name, phno;
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter phone no.: " ;
            cin >> phno;
            root = insert(root, name, phno);
            break;
        }
        case 2:{
            string name, phno;
            cout << "Enter name: ";
            cin >> name;
            root = remove(root, name);
            break;
        }
        case 3:{
            string name;
            cout << "Enter name: ";
            cin >> name;
            string phno = search(root, name);
            if (phno.empty())
            {
                cout << "Name not found\n";
            }
            else
            {
                cout << "Phone number: " << phno << endl;
            }
            break;
        }
        case 4:{
            printTableHeader();
            Ascending(root);
            break;
        }
        case 5:{
            printTableHeader();
            Descending(root);
            break;
        }
        case 6:{
            return 0;
        }
        default:
            cout << "Invalid choice\n";
        }
    }
    return 0;
}