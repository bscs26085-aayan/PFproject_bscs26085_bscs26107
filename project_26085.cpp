#include <iostream>
#include <string>
using namespace std;

const int SIZE = 8;

extern char board[SIZE][SIZE];

char getOpponent(char player);
bool isLegalMove(int row, int col, char player);
int countLegalMoves(char player);
void placeAndFlip(int row, int col, char player);

void setupBoard() {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = '.';
        }
    }

    board[3][3] = 'W';
    board[4][4] = 'W';
    board[3][4] = 'B';
    board[4][3] = 'B';
}

int countDiscs(char player) {
    int count = 0;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == player) {
                count++;
            }
        }
    }
    return count;
}

void printBoard(char player) {
    cout << endl;
    cout << "    a b c d e f g h" << endl;
    cout << "    ---------------" << endl;

    for (int r = 0; r < SIZE; r++) {
        cout << (r + 1) << " | ";
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == '.' && isLegalMove(r, c, player)) {
                cout << "* ";
            }
            else {
                cout << board[r][c] << " ";
            }
        }
        cout << "| " << (r + 1) << endl;
    }

    cout << "    ---------------" << endl;
    cout << "    a b c d e f g h" << endl;
    cout << endl;
    cout << "Black (B): " << countDiscs('B')
        << "   White (W): " << countDiscs('W') << endl;
}

void printLegalMoves(char player) {
    cout << "Valid moves: ";
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (isLegalMove(r, c, player)) {
                char letter = 'a' + c;
                cout << letter << (r + 1) << " ";
            }
        }
    }
    cout << endl;
}

bool parseMove(string input, int& row, int& col) {
    if (input.length() != 2) {
        return false;
    }

    char letter = input[0];
    char number = input[1];

    if (letter >= 'A' && letter <= 'H') {
        letter = letter - 'A' + 'a';
    }

    if (letter < 'a' || letter > 'h') {
        return false;
    }
    if (number < '1' || number > '8') {
        return false;
    }

    col = letter - 'a';
    row = number - '1';
    return true;
}

