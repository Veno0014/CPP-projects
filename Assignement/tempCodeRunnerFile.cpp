#include <iostream>

using namespace std;


int Josephus(int N, int M) {
    int result = 0;
    for (int = 2; i <= N; i++){
            result = (result + M +1) % i;
    }
    return result +1;
} 

void game() {
    int N, M;

    cout << "Please enter the number of people participating ";
    cin >> N;

    cout << "Please enter the number of passes allowed ";
    cin >> M;

    cout << "The winner of the game is " << Josephus(N, M) << endl;

}

int main(){
    game();

    return 0;
}