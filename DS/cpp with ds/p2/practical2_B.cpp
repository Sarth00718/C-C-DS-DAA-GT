#include <iostream>
using namespace std;

struct node {
    int coeff;
    int power;
    node* next;
};

node* createnode(int coeff, int power) {
    node* n = new node;
    n->coeff = coeff;
    n->power = power;
    n->next = NULL;
    return n;
}

void append(node** head, int coeff, int power) {
    node* n = createnode(coeff, power);
    if (*head == NULL) {
        *head = n;
    } 
    else {
        node* curr = *head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = n;
    }
}

void display(node* head) {
    while (head != NULL) {
        cout << head->coeff << "x^" << head->power;
        if (head->next != NULL) {
            cout << " + ";
        }
        head = head->next;
    }
    cout << endl;
}

node* add(node* head1, node* head2) {
    node* result = NULL;
    node* curr1 = head1;
    node* curr2 = head2;

    while (curr1 != NULL && curr2 != NULL) {
        if (curr1->power == curr2->power) {
            if (curr1->coeff + curr2->coeff != 0) 
                append(&result, curr1->coeff + curr2->coeff, curr1->power);
            curr1 = curr1->next;
            curr2 = curr2->next;
        } 
        else if (curr1->power > curr2->power) {
            append(&result, curr1->coeff, curr1->power);
            curr1 = curr1->next;
        } 
        else {
            append(&result, curr2->coeff, curr2->power);
            curr2 = curr2->next;
        }
    }

    while (curr1 != NULL) {
        append(&result, curr1->coeff, curr1->power);
        curr1 = curr1->next;
    }

    while (curr2 != NULL) {
        append(&result, curr2->coeff, curr2->power);
        curr2 = curr2->next;
    }

    return result;
}

int main() {
    node* p1 = NULL;
    node* p2 = NULL;

    int n1, n2;
    cout << "Enter the number of terms in the first polynomial: ";
    cin >> n1;

    cout << "Enter the terms of the first polynomial (coeff power):" << endl;
    for (int i = 0; i < n1; i++) {
        int coeff, power;
        cin >> coeff >> power;
        append(&p1, coeff, power);
    }

    cout << "Enter the number of terms in the second polynomial: ";
    cin >> n2;

    cout << "Enter the terms of the second polynomial (coeff power):" << endl;
    for (int i = 0; i < n2; i++) {
        int coeff, power;
        cin >> coeff >> power;
        append(&p2, coeff, power);
    }

    cout << "Polynomial 1: ";
    display(p1);
    cout << "Polynomial 2: ";
    display(p2);

    node* result = add(p1, p2);
    cout << "Result: ";
    display(result);

    return 0;
}
