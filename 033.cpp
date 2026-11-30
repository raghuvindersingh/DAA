#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* removeNthFromEnd(Node* head, int n) {

    Node* fast = head;
    Node* slow = head;
    Node* previous = NULL;

    for (int i = 0; i < n; i++) {
        fast = fast->next;
    }

    while (fast != NULL) {
        fast = fast->next;
        previous = slow;
        slow = slow->next;
    }

    if (previous == NULL) {
        head = head->next;
        delete slow;
    }
    else {
        previous->next = slow->next;
        delete slow;
    }

    return head;
}

int main() {
    Node* head = new Node{1, NULL};
    head->next = new Node{2, NULL};
    head->next->next = new Node{3, NULL};
    head->next->next->next = new Node{4, NULL};
    head->next->next->next->next = new Node{5, NULL};

    int n = 2;

    head = removeNthFromEnd(head, n);

    Node* temp = head;

    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }

    return 0;
}