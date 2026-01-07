#include <iostream>
using namespace std;

struct Node
{
    int coeff;
    int powX, powY, powZ;
    Node *next;
    Node(int c, int px, int py, int pz)
    {
        coeff = c;
        powX = px;
        powY = py;
        powZ = pz;
        next = NULL;
    }
};

void appendList(int coeff, int powX, int powY, int powZ, Node *&head)
{
    Node *newNode = new Node(coeff, powX, powY, powZ);
    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node *temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void polyadd(Node *poly1, Node *poly2, Node *&poly)
{
    while (poly1 != NULL && poly2 != NULL)
    {
        if (poly1->powX > poly2->powX ||
            (poly1->powX == poly2->powX && poly1->powY > poly2->powY) ||
            (poly1->powX == poly2->powX && poly1->powY == poly2->powY && poly1->powZ > poly2->powZ))
        {
            appendList(poly1->coeff, poly1->powX, poly1->powY, poly1->powZ, poly);
            poly1 = poly1->next;
        }
        else if (poly1->powX < poly2->powX ||
                 (poly1->powX == poly2->powX && poly1->powY < poly2->powY) ||
                 (poly1->powX == poly2->powX && poly1->powY == poly2->powY && poly1->powZ < poly2->powZ))
        {
            appendList(poly2->coeff, poly2->powX, poly2->powY, poly2->powZ, poly);
            poly2 = poly2->next;
        }
        else
        {
            appendList(poly1->coeff + poly2->coeff, poly1->powX, poly1->powY, poly1->powZ, poly);
            poly1 = poly1->next;
            poly2 = poly2->next;
        }
    }

    while (poly1 != NULL)
    {
        appendList(poly1->coeff, poly1->powX, poly1->powY, poly1->powZ, poly);
        poly1 = poly1->next;
    }

    while (poly2 != NULL)
    {
        appendList(poly2->coeff, poly2->powX, poly2->powY, poly2->powZ, poly);
        poly2 = poly2->next;
    }
}

void display(Node *node)
{
    while (node != NULL)
    {
        cout << node->coeff << "x^" << node->powX << "y^" << node->powY << "z^" << node->powZ;
        node = node->next;
        if (node != NULL && node->coeff >= 0)
        {
            cout << " + ";
        }
    }
    cout << endl;
}

int main()
{
    Node *poly1 = NULL, *poly2 = NULL, *poly = NULL;

    int num1 = 0, coeff = 0, x = 0, y = 0, z = 0;
    cout << "Enter the number of terms in the first Polynomial: ";
    cin >> num1;
    cout << "Enter Polynomial (coeff, powX, powY, powZ):" << endl;
    for (int i = 0; i < num1; i++)
    {
        cin >> coeff >> x >> y >> z;
        appendList(coeff, x, y, z, poly1);
    }

    int num2 = 0, coeff2 = 0, x1 = 0, y1 = 0, z1 = 0;
    cout << "Enter the number of terms in the second Polynomial: ";
    cin >> num2;
    cout << "Enter Polynomial (coeff, powX, powY, powZ):" << endl;
    for (int i = 0; i < num2; i++)
    {
        cin >> coeff2 >> x1 >> y1 >> z1;
        appendList(coeff2, x1, y1, z1, poly2);
    }

    cout << "1st Polynomial: ";
    display(poly1);

    cout << "2nd Polynomial: ";
    display(poly2);

    polyadd(poly1, poly2, poly);

    cout << "Resultant Polynomial: ";
    display(poly);

    return 0;
}