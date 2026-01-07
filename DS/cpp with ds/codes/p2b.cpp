#include <iostream>
using namespace std;

// Structure to represent a node in the linked list
struct Node {
    int coeff;
    int pow;
    Node* next;
    Node(int c, int p) : coeff(c), pow(p), next(NULL) {}
};

// Function to insert a new node in the linked list
void insert(Node*& head, int coeff, int pow) {
    Node* newNode = new Node(coeff, pow);
    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Function to display the polynomial
void display(Node* head) {
    while (head != NULL) {
        cout << head->coeff << "x^" << head->pow;
        if (head->next != NULL)
            cout << " + ";
        head = head->next;
    }
    cout << endl;
}

// Function to add two polynomials and return the sum
Node* addPolynomials(Node* poly1, Node* poly2) {
    Node* result = NULL;

    while (poly1 != NULL && poly2 != NULL) {
        if (poly1->pow > poly2->pow) {
            insert(result, poly1->coeff, poly1->pow);
            poly1 = poly1->next;
        } else if (poly1->pow < poly2->pow) {
            insert(result, poly2->coeff, poly2->pow);
            poly2 = poly2->next;
        } else {
            int sumCoeff = poly1->coeff + poly2->coeff;
            if (sumCoeff != 0) // Avoid zero coefficient terms
                insert(result, sumCoeff, poly1->pow);
            poly1 = poly1->next;
            poly2 = poly2->next;
        }
    }

    // If poly1 has remaining terms
    while (poly1 != NULL) {
        insert(result, poly1->coeff, poly1->pow);
        poly1 = poly1->next;
    }

    // If poly2 has remaining terms
    while (poly2 != NULL) {
        insert(result, poly2->coeff, poly2->pow);
        poly2 = poly2->next;
    }

    return result;
}

int main() {
    Node* poly1 = NULL;
    Node* poly2 = NULL;

    int n1, n2;
    cout << "Enter the number of terms in the first polynomial: ";
    cin >> n1;
    cout << "Enter the terms (coefficient and power) for the first polynomial:\n";
    for (int i = 0; i < n1; ++i) {
        int coeff, pow;
        cin >> coeff >> pow;
        insert(poly1, coeff, pow);
    }

    cout << "Enter the number of terms in the second polynomial: ";
    cin >> n2;
    cout << "Enter the terms (coefficient and power) for the second polynomial:\n";
    for (int i = 0; i < n2; ++i) {
        int coeff, pow;
        cin >> coeff >> pow;
        insert(poly2, coeff, pow);
    }

    // Display the first polynomial
    cout << "First Polynomial: ";
    display(poly1);

    // Display the second polynomial
    cout << "Second Polynomial: ";
    display(poly2);

    // Add the two polynomials and display the sum
    Node* sum = addPolynomials(poly1, poly2);

    cout << "Sum of the polynomials: ";
    display(sum);

    return 0;
}
