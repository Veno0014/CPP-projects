#include <iostream>

using namespace std;

struct Node {
    int player;
    Node* next;
    Node(int val) : player(val), next(nullptr) {}
};

int Josephus(int N, int M) {
    int outcome = 0;
    for (int i = 2; i <= N; i++) {
        outcome = (outcome + M + 1) % i;
    }
    return outcome + 1; 
}



int JosephusLinkLists(int N, int M) {
    Node* head = new Node(0);
    Node* prev = head;
    for (int i = 2; i <=N; i++){
        Node* temp = new Node(i);
        prev->next = temp;
        prev = temp;

    }
    prev->next = head;

    Node* curr = head;
    Node* before = prev;
    while (curr->next != curr){
        for(int count = 0; count < M; count++){
            before = curr;
            curr = curr->next;
        }

        before->next = curr->next;
        Node* del = curr;
        curr = curr->next;
        delete del;
    }
    int win_player = curr->player;
    delete curr;
    return win_player;
}

void game() {
    int N;
    int M;

    cout << "Enter Number of Players in Game ";
    cin >> N;

    cout << "Number of Passes Allowed ";
    cin >> M;

    cout << "The Winner number is " << Josephus(N, M) << endl;
    cout << "The Winning Player is " << JosephusLinkLists(N, M) << endl;
}

int main() {
    game();
    return 0;
}
