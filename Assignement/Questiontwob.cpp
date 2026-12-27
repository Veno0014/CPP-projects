#include <iostream>

using namespace std;


class List_Imp{
    struct Node{
        int data;
        Node*next;

        Node(int val): data(val), next(nullptr){}
    };

    Node*head;
    int size;

    public:
    List_Imp(): head(nullptr), size() {}

    ~List_Imp(){
        while(head){
            Node* temp = head;
            head=head->next;
            delete temp;
        }
           
    }

    void insert(int x){
        head = new Node(x);
        head->next = nullptr ? nullptr : head->next;
        head->next = nullptr;

    }

    void insert_front(int x){
        Node* n = new Node(x);
        n->next = head;
        head = n;
    }

    bool find(int x){
        if(!head) 
        return false;
        if(head->data == x)
        return true;

        Node* prev = head;
        Node* curr = head->next;

        while(curr && curr->data !=x){
            prev = curr;
            curr= curr->next;

        }

        if(!curr) return false;

        prev->next = curr->next;
        curr->next = head;
        head = curr;

        return true;
    }

    void display() const{
        cout << "List: ";
        for (Node*p = head; p; p=p->next)
            cout<< p->data << " ";
        cout << "\n";
    }

   
    

    

};



int main(){
    List_Imp L;

    L.insert(10);
    L.insert(30);
    L.insert(50);
    L.insert(70);
    L.insert(90);
    L.insert(110);

    L.find(70);
    L.display();

    L.find(30);
    L.display();

    return 0;
}