#include <iostream>

using namespace std;

class AdjustingList {
    private:
        int*arr;
        int total;
        int size;

    public:
        AdjustingList(int ta) {
            total = ta;
            arr = new int[total];
            size = 0;

        }

        ~AdjustingList(){
            delete[] arr;

        }
        
        void insert(int no) {
            if (size == total){
                cout << "List is at capacity.\n";
                return;
            }

            for (int i = size; i > 0; --i){
                arr[i] = arr[i-1];
            }
            arr[0] = no;
            size++;
        }

        bool find(int no) {
            int idx = -1;

            for(int i = 0; i < size; ++i){
                if(arr[i] == no){
                    idx = i;
                    break;
                }
            }
            if(idx == -1){
                cout << "Invallid Value.\n";
                return false;
            }

            int fndno = arr[idx];
            for(int i = idx; i > 0; --i){
                arr[i] = arr[i-1];

            }
            arr[0] = fndno;

            return true;
        }

        void display() const{
            cout << "List: ";
            for(int i = 0; i < size; ++i) {
                cout << arr[i] << " ";
            }
            cout << "\n";
        }


};

int main() {
    AdjustingList sal(30);

    sal.insert(10);
    sal.insert(30);
    sal.insert(50);
    sal.insert(70);
    sal.insert(90);
    sal.insert(110);

    sal.find(30);
    sal.display();

    sal.find(50);
    sal.display();

    return 0;
}