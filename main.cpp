#include <iostream>
using namespace std;

const int MAX_SIZE = 10;
int gridSize = 0;

void printBoard(char board[MAX_SIZE][MAX_SIZE]) {
    cout << "\t";
    for (int c = 0; c < gridSize; c++) {
        cout << c << "\t";
    }
    cout << "\n\n";
    for (int r = 0; r < gridSize; r++) {
        cout << r <<"\t";
        for (int c = 0; c < gridSize; c++) {
            if (board[r][c] == 'S') {
                    cout << "~\t";
            } else {
                    cout << board[r][c] << "\t";
            }
        }
        cout << "\n\n";
    }
}
int main() {
    do {
        cout << "Enter Size Of Grid (3-10): ";
        cin >> gridSize;
        if (gridSize < 3 || gridSize > MAX_SIZE) {
            cout << "Invalid size! Try again.\n\n";
        }
    } while (gridSize < 3 || gridSize > MAX_SIZE);

    char board[MAX_SIZE][MAX_SIZE];
    for (int r = 0; r < gridSize; r++) {
        for (int c = 0; c < gridSize; c++) {
            board[r][c] = '~';
        }
    }
    board[0][1] = 'S';
    board[2][2] = 'S';
    board[2][0] = 'S';
    int shipsLeft = 3;

    cout <<"----BATTLESHIP----\n\n";

    int mode = 0;
    do {
        cout << "1. vs Player\n";
        cout << "2. vs CPU\n";
        cout << "Choose mode: ";
        cin >> mode;
        if (mode == 1) {
            cout << "vs Player Selected\n";
        } else if (mode == 2) {
            cout << "vs CPU Selected\n";
        } else {
            cout << "Invalid choice! Enter 1 or 2.\n";
        }
    } while (mode != 1 && mode != 2);

    while (shipsLeft > 0) {
        printBoard(board);
        int r,c;
        cout << "Enter row and col (0-" << (gridSize - 1) << "): ";
        cin >> r >> c;

        if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
            cout << "Invalid coordinates! Try again.\n\n";
        }else if (board[r][c] == 'S') {
            cout << "HIT!\n\n";
            board[r][c] = 'X';
            shipsLeft--;
        }else if (board[r][c] == '~') {
            cout << "MISS!\n\n";
            board[r][c] = '!';
        }else {
            cout << "Already fired there!\n\n";
        }
    }
    printBoard(board);
    cout << "\nAll ships sunk!\n";
    return 0;
}