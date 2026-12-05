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


char board[SIZE][SIZE];

int dRow[8] = { -1, -1, -1, 0, 0, 1, 1, 1 };
int dCol[8] = { -1, 0, 1, -1, 1, -1, 0, 1 };

bool isOnBoard(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

char getOpponent(char player) {
    if (player == 'B') {
        return 'W';
    }
    return 'B';
}

int countFlipsInDirection(int row, int col, int dr, int dc, char player) {
    char opponent = getOpponent(player);
    int r = row + dr;
    int c = col + dc;
    int count = 0;

    while (isOnBoard(r, c) && board[r][c] == opponent) {
        count++;
        r += dr;
        c += dc;
    }

    if (count > 0 && isOnBoard(r, c) && board[r][c] == player) {
        return count;
    }
    return 0;
}

bool isLegalMove(int row, int col, char player) {
    if (!isOnBoard(row, col) || board[row][col] != '.') {
        return false;
    }

    for (int d = 0; d < 8; d++) {
        if (countFlipsInDirection(row, col, dRow[d], dCol[d], player) > 0) {
            return true;
        }
    }
    return false;
}

int countLegalMoves(char player) {
    int count = 0;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (isLegalMove(r, c, player)) {
                count++;
            }
        }
    }
    return count;
}

void placeAndFlip(int row, int col, char player) {
    for (int d = 0; d < 8; d++) {
        int flips = countFlipsInDirection(row, col, dRow[d], dCol[d], player);

        int r = row + dRow[d];
        int c = col + dCol[d];
        for (int i = 0; i < flips; i++) {
            board[r][c] = player;
            r += dRow[d];
            c += dCol[d];
        }
    }

    board[row][col] = player;
}

int main() {
    setupBoard();

    char currentPlayer = 'B';

    cout << "=== REVERSI ===" << endl;
    cout << "Black = B, White = W, * = valid move" << endl;
    cout << "Type a move like d3, or q to quit." << endl;

    while (true) {
        printBoard(currentPlayer);

        if (countLegalMoves(currentPlayer) == 0) {
            cout << currentPlayer << " has no legal moves. Stopping." << endl;
            break;
        }

        if (currentPlayer == 'B') {
            cout << endl << "Black's turn." << endl;
        }
        else {
            cout << endl << "White's turn." << endl;
        }
        printLegalMoves(currentPlayer);

        bool moveDone = false;
        while (!moveDone) {
            cout << "Enter your move: ";
            string input;
            getline(cin, input);

            if (!cin) {
                cout << endl << "Input closed. Goodbye!" << endl;
                return 0;
            }

            if (input == "q" || input == "Q") {
                cout << "Goodbye!" << endl;
                return 0;
            }

            int row, col;
            if (!parseMove(input, row, col)) {
                cout << "Invalid input. Use a letter a-h and a number 1-8, like d3." << endl;
            }
            else if (!isLegalMove(row, col, currentPlayer)) {
                cout << "That move is not legal. Pick one of the * squares." << endl;
            }
            else {
                placeAndFlip(row, col, currentPlayer);
                moveDone = true;
            }
        }

        currentPlayer = getOpponent(currentPlayer);
    }

    return 0;
}