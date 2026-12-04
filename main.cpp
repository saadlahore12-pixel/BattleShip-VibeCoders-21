#include <iostream>
using namespace std;
const int SIZE = 5;
void printBoard(char board[SIZE][SIZE]) {
    cout << "  0 1 2 3 4\n";
    for (int r = 0; r < SIZE; r++) {
        cout << r <<" ";
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 'S') {
                    cout << "~ ";
            } else {
                    cout << board[r][c] << " ";
            }
        }
        cout << "\n";
    }
}
int main() {
    char board[SIZE][SIZE];
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = '~';
        }
    }
    board[0][1] = 'S';
    board[2][3] = 'S';
    board[4][0] = 'S';
    int shipsLeft = 3;
    cout <<"===BATTLESHIP:PHASE1===\n";

    while (shipsLeft > 0) {
        printBoard(board);
        int r,c;
        cout << "Enter row and col(0-4): ";
        cin >> r >> c;

        if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) {
            cout << "Invalid coordinates! Try again.\n\n";
        }else if (board[r][c] == 'S') {
            cout << "HIT!\n\n";
            board[r][c] = 'X';
            shipsLeft--;
        }else if (board[r][c] == '~') {
            cout << "MISS!\n\n";
            board[r][c] = 'O';
        }else {
            cout << "Already fired there!\n\n";
        }
    }
    printBoard(board);
    cout << "\nAll ships sunk! Phase 1 complete.\n";
    return 0;
}