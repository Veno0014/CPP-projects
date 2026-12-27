#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
};

class AdjustingList {
private:
    Node* head;

public:
    AdjustingList() {
        head = nullptr;
    }

    // Insert at end
    void insert(int x) {
        Node* newNode = new Node(x);
        if (!head) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    // Search with Move-To-Front heuristic
    bool search(int x) {
        if (!head) return false;

        if (head->data == x) {
            return true; // already at front
        }

        Node* prev = head;
        Node* curr = head->next;

        while (curr) {
            if (curr->data == x) {
                // Move current node to front
                prev->next = curr->next;
                curr->next = head;
                head = curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    // Remove a node
    void remove(int x) {
        if (!head) return;

        if (head->data == x) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* prev = head;
        Node* curr = head->next;

        while (curr) {
            if (curr->data == x) {
                prev->next = curr->next;
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    // Display list
    void display() {
        Node* temp = head;
        while (temp) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    // Destructor
    ~AdjustingList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    AdjustingList list;

    list.insert(10);
    list.insert(30);
    list.insert(50);
    list.insert(70);
    list.insert(90);

    cout << "Original List:\n";
    list.display();

    cout << "\nSearching for 50 (moves to front):\n";
    list.search(50);
    list.display();

    cout << "\nSearching for 70 (moves to front):\n";
    list.search(70);
    list.display();

    cout << "\nRemoving 90:\n";
    list.remove(90);
    list.display();

    return 0;
}
