const int SIZE = 8;

char board[SIZE][SIZE];

int dRow[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dCol[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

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