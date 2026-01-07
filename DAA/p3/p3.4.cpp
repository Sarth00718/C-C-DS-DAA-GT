/* REVERSE NODES IN K-GROUP

Given the head of a linked list, reverse the nodes of the list k at a time and return the modified list.
If the number of nodes is not a multiple of k, the remaining nodes at the end should remain as is.
You may not alter the values in the list's nodes, only the nodes themselves.

Example 1:
Input: head = [1,2,3,4,5], k = 2
Output: [2,1,4,3,5]

Example 2:
Input: head = [1,2,3,4,5], k = 3
Output: [3,2,1,4,5]
*/

#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* reverseKGroup(ListNode* head, int k) {
    int cnt = 0;
    ListNode* curr = head;
    while (curr && cnt < k) {
        curr = curr->next;
        cnt++;
    }

    if (cnt < k) return head;

    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    curr = head;
    cnt = 0;

    while (curr && cnt < k) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
        cnt++;
    }

    if (next) head->next = reverseKGroup(next, k);
    return prev;
}

void printList(ListNode* head) {
    while (head) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    int n, k;
    cout << "Enter number of nodes: ";
    cin >> n;

    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    cout << "Enter " << n << " node values:\n";
    for (int i = 0; i < n; ++i) {
        int val;
        cin >> val;
        ListNode* node = new ListNode(val);
        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }

    cout << "Enter k: ";
    cin >> k;

    head = reverseKGroup(head, k);
    cout << "Modified List: ";
    printList(head);

    return 0;
}