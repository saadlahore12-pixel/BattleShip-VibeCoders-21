#include <iostream>
using namespace std;
const int SIZE = 5;
void printBoard(char board[SIZE][SIZE]) {
    cout << "0 1 2 3 4\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i <<" ";
        for (int j = 0; j < SIZE; j++) {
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
    char board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '~';
        }
    }
    board[0][1] = 'S';
    board[2][3] = 'S';
    board[4][0] = 'S';
    int shipsLeft = 3;
    cout <<"===BATTLESHIP:PHASE1===";
    while (shipsLeft > 0) {
        printBoard(board);
        int i,j;
        cout << "Enter row and col(0-4): ";
        cin >> i >> j;

        if (i < 0 || i >= SIZE || j < 0 || j >= SIZE) {
            cout << "Invalid coordinates! Try again.\n\n";
        }else if (board[i][j] == 'S') {
            cout << "HIT!\n\n";
            board[i][j] = 'X';
            shipsLeft--;
        }else if (board[i][j] == '~') {
            cout << "MISS!\n\n";
            board[i][j] = 'O';
        }else {
            cout << "Already fired there!\n\n";
        }
    }
    printBoard(board);
    cout << "\nAll ships sunk! Phase 1 complete.\n";
    return 0;
}