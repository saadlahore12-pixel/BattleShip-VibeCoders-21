#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
using namespace std;

const int MAX_SIZE = 10;
int gridSize = 0;


// pura boared is se print hoga
void printBoard(char board[MAX_SIZE][MAX_SIZE]) {
    cout << "\t";
    for (int c = 0; c < gridSize; c++) {
        cout << c << "\t";
    }
    cout << "\n\n";

    for (int r = 0; r < gridSize; r++) {
        cout << r << "\t";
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


// phla main se tesra option showww krna hoga tb yeh call hoga
void showInstructions() {
    cout << "\n=============================================================\n";
    cout <<  "                        HOW TO PLAY                           \n";
    cout << "=============================================================\n\n";
    cout << "1. Choose '1. New Game' and pick a grid size from 3 to 10.\n";
    cout << "2. Choose '1. vs Player' or '2. vs CPU'.\n";
    cout << "3. Each player places 3 ships using row and column numbers (e.g., 0 2).\n";
    cout << "4. Take turns firing at row and column coordinates to sink all 3 opponent ships:\n";
    cout << " '~' = Water / Hidden Ship\n";
    cout << " 'X' = Hit\n";
    cout << " 'O' = Miss\n";
    cout << "5. During your turn, enter 'x' (or 'X') to SAVE and return to the menu or enter 'y' (or 'Y') to return to the menu without saving.\n";
    cout << "6. Choose '2. Load Game' from the Main Menu and enter your saved file name to continue where you left off.\n";
    cout << "------------------------------------------------------------------------------------------------------------------------\n\n";
}


// files ka istemal krta hua yeh function present game ko store krlega - by abdullah
void saveGame(char board1[MAX_SIZE][MAX_SIZE], char board2[MAX_SIZE][MAX_SIZE],
              int mode, int turn, int shipsLeft1, int shipsLeft2) {
    string fileName;
    cout << "Enter unique file name to save (e.g., match1.txt): ";
    cin >> fileName;

    ofstream outFile(fileName);
    if (!outFile) {
        cout << "Could not save game!\n\n";
        return;
    }

    outFile << gridSize << " " << mode << " " << turn << " "
            << shipsLeft1 << " " << shipsLeft2 << "\n";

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
    cout << "Game saved to '" << fileName << "'!\n\n";
}


// yeh saved files se game load krlega - by abdullah
bool loadGame(char board1[MAX_SIZE][MAX_SIZE], char board2[MAX_SIZE][MAX_SIZE],
              int &mode, int &turn, int &shipsLeft1, int &shipsLeft2) {
    string fileName;
    cout << "Enter file name to load (e.g., match1.txt): ";
    cin >> fileName;

    ifstream inFile(fileName);
    if (!inFile) {
        cout << "File not found!\n\n";
        return false;
    }

    inFile >> gridSize >> mode >> turn >> shipsLeft1 >> shipsLeft2;

    for (int r = 0; r < gridSize; r++) {
        for (int c = 0; c < gridSize; c++) {
            inFile >> board1[r][c];
        }
    }

    for (int r = 0; r < gridSize; r++) {
        for (int c = 0; c < gridSize; c++) {
            inFile >> board2[r][c];
        }
    }

    inFile.close();
    cout << "Game loaded from '" << fileName << "'!\n\n";
    return true;
}


// to start a match pvp vs cpu both
void playMatch(char board1[MAX_SIZE][MAX_SIZE], char board2[MAX_SIZE][MAX_SIZE],
               int mode, int &turn, int &shipsLeft1, int &shipsLeft2) {
    while (shipsLeft1 > 0 && shipsLeft2 > 0) {
        if (turn == 1 || mode == 1) {
            string first, second;
            if (turn == 1) {
                cout << "\n------------------ Player 1's Turn ------------------\n";
                printBoard(board2);
            } else {
                cout << "\n------------------ Player 2's Turn ------------------\n";
                printBoard(board1);
            }

            cout << " | x = Save & Menu | y = Menu|\nEnter row and col (0-" << (gridSize - 1) << ") : ";
            cin >> first;

            if (first == "x" || first == "X") {
                saveGame(board1, board2, mode, turn, shipsLeft1, shipsLeft2);
                return;
            }
            if (first == "y" || first == "Y") {
                cout << "Returning to main menu...\n\n";
                return;
            }

            cin >> second;
            int r = stoi(first);
            int c = stoi(second);

            if (turn == 1) {
                if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                    cout << "Invalid coordinates! Try again.\n\n";
                } else if (board2[r][c] == 'S') {
                    cout << "Hit!\n\n";
                    board2[r][c] = 'X';
                    shipsLeft2--;
                    turn = 2;
                } else if (board2[r][c] == '~') {
                    cout << "Miss!\n\n";
                    board2[r][c] = 'O';
                    turn = 2;
                } else {
                    cout << "Already fired there!\n\n";
                }
            } else {
                if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                    cout << "Invalid coordinates! Try again.\n\n";
                } else if (board1[r][c] == 'S') {
                    cout << "Hit!\n\n";
                    board1[r][c] = 'X';
                    shipsLeft1--;
                    turn = 1;
                } else if (board1[r][c] == '~') {
                    cout << "Miss!\n\n";
                    board1[r][c] = 'O';
                    turn = 1;
                } else {
                    cout << "Already fired there!\n\n";
                }
            }
        } else {                                                    // vs cpu khelna hoga to else chlega
            int r, c;
            do {
                r = rand() % gridSize;
                c = rand() % gridSize;
            } while (board1[r][c] == 'X' || board1[r][c] == 'O');

            cout << "\n------------------ CPU's Turn ------------------\n";
            cout << "CPU fires at (" << r << ", " << c << "): ";
            if (board1[r][c] == 'S') {
                cout << "Hit!\n\n";
                board1[r][c] = 'X';
                shipsLeft1--;
            } else {
                cout << "Miss!\n\n";
                board1[r][c] = 'O';
            }
            turn = 1;
        }
    }

    if (shipsLeft2 == 0) {
        printBoard(board2);
        cout << (mode == 1 ? "\nPlayer 1 wins!\n\n" : "\nYou win!\n\n");
    } else {
        printBoard(board1);
        cout << (mode == 1 ? "\nPlayer 2 wins!\n\n" : "\nCPU wins!\n\n");
    }
}

int main() {
    srand(time(0));

    char board1[MAX_SIZE][MAX_SIZE];
    char board2[MAX_SIZE][MAX_SIZE];
    int mode = 0;
    int turn = 1;
    int shipsLeft1 = 3;
    int shipsLeft2 = 3;

    int choice = 0;
    do {
        cout << "===============================\n";
        cout << "        BATTLESHIP MENU        \n";
        cout << "===============================\n\n";
        cout << "1. New Game\n";
        cout << "2. Load Game\n";
        cout << "3. Instructions\n";
        cout << "4. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        if (choice == 1) {
            do {
                cout << "\nEnter Size Of Grid (3-10): ";
                cin >> gridSize;
                if (gridSize < 3 || gridSize > MAX_SIZE) {
                    cout << "Invalid size! Try again.\n";
                }
            } while (gridSize < 3 || gridSize > MAX_SIZE);

            for (int r = 0; r < gridSize; r++) {
                for (int c = 0; c < gridSize; c++) {
                    board1[r][c] = '~';
                    board2[r][c] = '~';
                }
            }

            shipsLeft1 = 3;
            shipsLeft2 = 3;
            turn = 1;

            do {
                cout << "\n1. vs Player\n";
                cout << "2. vs CPU\n";
                cout << "Choose mode: ";
                cin >> mode;
            } while (mode != 1 && mode != 2);

            if (mode == 1) {
                int placed1 = 1;
                cout << "\n------------------ Player 1: Place 3 Ships ------------------\n";
                while (placed1 <= 3) {
                    int r, c;
                    cout << "Ship " << placed1 << " row and col (0-" << (gridSize - 1) << "): ";
                    cin >> r >> c;
                    if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                        cout << "Invalid coordinates!\n";
                    } else if (board1[r][c] == 'S') {
                        cout << "Already a ship there!\n";
                    } else {
                        board1[r][c] = 'S';
                        placed1++;
                    }
                }

                cout << "\n\n\n\n\n\n\n\n";

                int placed2 = 1;
                cout << "------------------ Player 2: Place 3 Ships ------------------\n";
                while (placed2 <= 3) {
                    int r, c;
                    cout << "Ship " << placed2 << " row and col (0-" << (gridSize - 1) << "): ";
                    cin >> r >> c;
                    if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                        cout << "Invalid coordinates!\n";
                    } else if (board2[r][c] == 'S') {
                        cout << "Already a ship there!\n";
                    } else {
                        board2[r][c] = 'S';
                        placed2++;
                    }
                }
            } else {
                int placed1 = 1;
                cout << "\n------------------ Player 1: Place 3 Ships ------------------\n";
                while (placed1 <= 3) {
                    int r, c;
                    cout << "Ship " << placed1 << " row and col (0-" << (gridSize - 1) << "): ";
                    cin >> r >> c;
                    if (r < 0 || r >= gridSize || c < 0 || c >= gridSize) {
                        cout << "Invalid coordinates!\n";
                    } else if (board1[r][c] == 'S') {
                        cout << "Already a ship there!\n";
                    } else {
                        board1[r][c] = 'S';
                        placed1++;
                    }
                }

                int placedCpu = 1;
                while (placedCpu <= 3) {
                    int r = rand() % gridSize;
                    int c = rand() % gridSize;
                    if (board2[r][c] != 'S') {
                        board2[r][c] = 'S';
                        placedCpu++;
                    }
                }
                cout << "\nCPU has placed 3 ships!\n";
            }

            playMatch(board1, board2, mode, turn, shipsLeft1, shipsLeft2);
        } else if (choice == 2) {
            if (loadGame(board1, board2, mode, turn, shipsLeft1, shipsLeft2)) {
                playMatch(board1, board2, mode, turn, shipsLeft1, shipsLeft2);
            }
        } else if (choice == 3) {
            showInstructions();
        } else if (choice == 4) {
            cout << "Goodbye!\n";
        } else {
            cout << "Invalid choice!\n\n";
        }
    } while (choice != 4);
}






