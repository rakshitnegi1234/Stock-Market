#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = nullptr;
    }
};

Node* reverseLinkedList(Node* head) {
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next; // Save next node
        current->next = previous;       // Reverse current link
        previous = current;             // Move previous forward
        current = nextNode;             // Move current forward
    }

    return previous; // New head
}

void printLinkedList(Node* head) {
    while (head != nullptr) {
        cout << head->data << " -> ";
        head = head->next;
    }

    cout << "NULL\n";
}

int main() {
    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);

    cout << "Original: ";
    printLinkedList(head);

    head = reverseLinkedList(head);

    cout << "Reversed: ";
    printLinkedList(head);

    return 0;
}
