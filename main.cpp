#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

const int MAX_SIZE = 10;
const string SAVE_FILE = "battleship_save.txt";
int gridSize = 0;

void clearinput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void initBoard(char board[MAX_SIZE][MAX_SIZE], int size) {
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            board[r][c] = '~';
        }
    }
}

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

bool saveGame(int mode, int turn, int shipLeft1, int shipLeft2, char board1[MAX_SIZE][MAX_SIZE], char board2[MAX_SIZE][MAX_SIZE]) {
    ofstream outFile(SAVE_FILE);
    if (!outFile.is_open()) {
        cout << "Error: could not open save file for writing. \n\n";
    }
    outFile << gridSize << " " << mode << " " << turn << " " << shipLeft1 << " " << shipLeft2 << " ";
    for (int r = 0; r < gridSize; r++) {
        for (int c = 0; c < gridSize; c++) {
            outFile << board1[r][c] << " ";
        }
        outFile << "\n";
    }
    for (int r = 0; r < gridSize; r++) {
        for (int c = 0; c < gridSize; c++) {
            outFile << board2[r][c] << " ";
        }
        outFile << "\n";
    }
    outFile.close();
    cout << "Game saved successfully to " << SAVE_FILE << "!\n\n";
    return true;
}

bool loadGame(int mode, int turn, int shipLeft1, int shipLeft2, char board1[MAX_SIZE][MAX_SIZE], char board2[MAX_SIZE][MAX_SIZE]) {
    ifstream inFile(SAVE_FILE);
    if (!inFile.is_open()) {
        cout << "No saved game found" << SAVE_FILE << "\n\n";
        return false;
    }
    int loadedSize = 0;
    if (!(inFile >> loadedSize >> mode >> turn >> shipLeft1 >> shipLeft2)) {
        cout << "Error: Invalid saved game setting. \n\n";
        inFile.close();
        return false;
    }
    gridSize = loadedSize;

    for (int r = 0; r < gridSize; r++ ) {
        for (int c = 0; c < gridSize; c++) {
            if (!(inFile >> board1[r][c])) {
                cout << "Error: Corrupted board 1 data.\n\n";
                inFile.close();
                return false;
            }
        }
    }
    for (int r = 0; r < gridSize; r++ ) {
        for (int c = 0; c < gridSize; c++) {
            if (!(inFile >> board2[r][c])) {
                cout << "Error: Corrupted board 2 data.\n\n";
                inFile.close();
                return false;
            }
        }
    }
    inFile.close();
    cout << "Saved game Loaded! Resuming mode" << (mode == 1 ? "vs Player" : "vs CPU") << "(Grid " << gridSize <<"x" << gridSize << ")...\n\n";
    return true;
}

int main() {
    srand(time(0));
    cout <<"----BATTLESHIP----\n\n";
    do {
        cout << "Enter Size Of Grid (3-10): ";
        cin >> gridSize;
        if (gridSize < 3 || gridSize > MAX_SIZE) {
            cout << "Invalid size! Try again.\n\n";
        }
    } while (gridSize < 3 || gridSize > MAX_SIZE);
    char board1[MAX_SIZE][MAX_SIZE];
    char board2[MAX_SIZE][MAX_SIZE];
    for (int r = 0; r < gridSize; r++) {
        for (int c = 0; c < gridSize; c++) {
            board1[r][c] = '~';
            board2[r][c] = '~';
        }
    }

    int mode = 0;
    do {
        cout << "1. vs Player\n";
        cout << "2. vs CPU\n";
        cout << "Choose mode: ";
        cin >> mode;

        if (mode == 1) {
            cout << "vs Player Selected\n";

            int placed1=1;
            cout << "--- Player 1: Place 3 Ships ---\n";
            while (placed1<=3) {
                int r ,c;
                cout << "Enter Your Ship " << placed1 << " row and col (0-" << (gridSize - 1) << "): ";
                cin >> r >> c;

                if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                    cout << "Invalid coordinates! Try again.\n\n";
                }
                else if (board1[r][c] == 'S') {
                    cout << "Ship already placed there! Choose another spot.\n";
                }
                else {
                    board1[r][c] = 'S';
                    placed1++;

                }
            }

            cout <<"\n\n\n\n\n\n\n\n";

            int placed2=1;

            cout << "--- Player 2: Place 3 Ships ---\n";
            while (placed2<=3) {
                int r ,c;
                cout << "Enter Your Ship " << placed2 << " row and col (0-" << (gridSize - 1) << "): ";
                cin >> r >> c;

                if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                    cout << "Invalid coordinates! Try again.\n\n";
                }
                else if (board2[r][c] == 'S') {
                    cout << "Ship already placed there! Choose another spot.\n";
                }
                else {
                    board2[r][c] = 'S';
                    placed2++;
                }
            }
            int shipsLeft1 = 3;
            int shipsLeft2 = 3;
            int turn = 1;

            while (shipsLeft1 > 0 && shipsLeft2 > 0) {
                int r,c;

                if (turn == 1) {
                    cout << "\n---- Player 1's Turn ----\n";
                    printBoard(board2);      //as in 1's turn 2.s board will be guessed by layer 1
                    cout << "Enter row and col (0-" << (gridSize - 1) << "): ";
                    cin >> r >> c;

                    if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                        cout << "Invalid coordinates! Try again.\n\n";
                    }
                    else if (board2[r][c] == 'S') {
                        cout <<"Hit!\n\n";
                        board2[r][c] = 'X';
                        shipsLeft2--;
                        turn = 2;
                    }
                    else if (board2[r][c] == '~') {
                        cout << "Miss!\n\n";
                        board2[r][c] = 'O';
                        turn = 2;
                    }
                    else {
                        cout << "Already fired there!\n\n";
                    }
                }else {
                    cout << "\n---- Player 2's Turn ----\n";
                    printBoard(board1);                   // as on 2's turn the board of 1's will be guessed
                    cout << "Enter row and col (0-" << (gridSize - 1) << "): ";
                    cin >> r >> c;

                    if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                        cout << "Invalid coordinates! Try again.\n\n";
                    }
                    else if (board1[r][c] == 'S') {
                        cout << "Hit!\n\n";
                        board1[r][c] = 'X';
                        shipsLeft1--;
                        turn=1;
                    }
                    else if (board1[r][c] == '~') {
                        cout << "Miss!\n\n";
                        board1[r][c] = 'O';
                        turn=1;
                    }
                    else {
                        cout << "Already fired there!\n\n";
                    }
                }
            }
            if (shipsLeft2 == 0) {
                printBoard(board2);
                cout << "\nPlayer 1 sunk all ships and wins!\n";
            }
            else {
                printBoard(board1);
                cout << "\nPlayer 2 sunk all ships and wins!\n";
            }
        }
        else if (mode == 2) {
            cout << "vs CPU Selected\n";

            int placed1 = 1;
            cout << "\n--- Player 1: Place 3 Ships ----\n";
            while (placed1 <= 3) {
                int r ,c;
                cout << "Enter Your Ship " << placed1 << "row and col (0-" << (gridSize - 1) << "): ";
                cin >> r >> c;

                if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                    cout << "Invalid coordinates! Try again.\n\n";
                }
                else if (board1[r][c] == 'S') {
                    cout << "Ship already placed there! Choose another spot.\n";
                }
                else {
                    board1[r][c] = 'S';
                    placed1++;
                }
            }
            int placedCpu = 1;
            while (placedCpu <= 3) {
                int r = rand() % gridSize ;
                int c = rand() % gridSize ;

                if (board2[r][c] != 'S') {
                    board2[r][c] = 'S';
                    placedCpu++;
                }
            }
            cout <<"\nCPU has Placed 3 Ships\n";

            int shipsleft1 = 3;
            int shipsleft2 = 3;
            int turn = 1;

            while (shipsleft1 > 0 && shipsleft2 > 0) {
                if (turn == 1) {
                    int r ,c;
                    cout << "\n--- Player 1's Turn ----\n";
                    printBoard(board2);
                    cout << "Enter row and col (0-" << (gridSize - 1) << "): ";
                    cin >> r >> c;

                    if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                        cout << "Invalid coordinates! Try again.\n\n";
                    }
                    else if (board2[r][c] == 'S') {
                        cout << "Hit!\n\n";
                        board2[r][c] = 'X';
                        shipsleft2--;
                        turn = 2;
                    }
                    else if (board2[r][c] == '~') {
                        cout << "Miss!\n\n";
                        board2[r][c] = 'O';
                        turn = 2;
                    }
                    else {
                        cout << "Already fired there!\n\n";
                    }
                }
                else {
                    int r ,c;
                    bool validShot = false;

                    while (!validShot) {
                        r = rand() % gridSize ;
                        c = rand() % gridSize ;

                        if (board1[r][c] != 'X' && board1[r][c] != 'O') {
                            validShot = true;
                        }
                    }

                    cout <<"\nCPU's Turn ----\n";
                    cout << "CPU fires at (" << r << "," << c << "): ";

                    if (board1[r][c] == 'S') {
                        cout << "Hit!\n\n";
                        board1[r][c] = 'X';
                        shipsleft1--;
                    }
                    else {
                        cout << "Miss!\n\n";
                        board1[r][c] = 'O';
                    }
                    turn = 1;
                }
            }

            if (shipsleft2 == 0) {
                printBoard(board2);
                cout << "\nYou sunk all CPU ships! Player 1 wins!\n";
            } else {
                printBoard(board1);
                cout << "\nCPU sunk all your ships! CPU wins!\n";
            }
        }
        else {
            cout << "Invalid choice! Enter 1 or 2.\n";
        }
    } while (mode != 1 && mode != 2);
}