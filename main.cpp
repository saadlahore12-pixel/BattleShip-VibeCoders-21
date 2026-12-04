#include <iostream>
using namespace std;

const int size = 5;

void printBoard(char board[size][size]) {
    cout << "0 1 2 3 4\n";
    for (int i = 0; i < size; i++) {
        cout << i <<" ";
        for (int j = 0; j < size; j++) {
            if (board[i][j] == 'S') {
                if (board[i][j] == 'S') {
                    cout << "~ ";
                } else {
                    cout << board[i][j] << " ";
                }
            }
            cout << endl;
        }
    }
}
int main() {
    cout << "Hello World";
}