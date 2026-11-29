#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

bool hasCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL) {

        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

int main() {
    Node* first = new Node{10, NULL, NULL};
    Node* second = new Node{20, NULL, first};
    Node* third = new Node{30, NULL, second};

    first->next = second;
    second->next = third;

    // Creating cycle
    third->next = first;

    if (hasCycle(first))
        cout << "Cycle detected";
    else
        cout << "No cycle";

    return 0;
}