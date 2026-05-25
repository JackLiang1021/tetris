#include <curses.h>
#include <vector>

int const BOARD_WIDTH = 10;
int const BOARD_HEIGHT = 20;
const char* EMPTY = "  ";
const char* BLOCK = "[]";
const char* WALL  = "| ";
const int ORIGIN_ROW = 1;
const int ORIGIN_COL = 2;


const int tetromino[7][16] = {
    // I
    { 0,0,1,0,
      0,0,1,0,
      0,0,1,0,
      0,0,1,0 },

    // O
    { 0,1,1,0,
      0,1,1,0,
      0,0,0,0,
      0,0,0,0 },

    // T
    { 0,1,0,0,
      0,1,1,0,
      0,1,0,0,
      0,0,0,0 },

    // S
    { 0,0,1,0,
      0,1,1,0,
      0,1,0,0,
      0,0,0,0 },

    // Z
    { 0,1,0,0,
      0,1,1,0,
      0,0,1,0,
      0,0,0,0 },

    // L
    { 0,1,0,0,
      0,1,0,0,
      0,1,1,0,
      0,0,0,0 },

    // J
    { 0,0,1,0,
      0,0,1,0,
      0,1,1,0,
      0,0,0,0 },
};

int Rotate(int px, int py, int rotation) {
    switch (rotation % 4) {
        case 0: return py * 4 + px;
        case 1: return 12 + py - (px * 4);
        case 2: return 15 - (py * 4) - px;
        case 3: return 3 - py + (px * 4);
    }
    return 0;
}

void drawBoard(const std::vector<std::vector<int>>& board) {

    for (int i = 0; i < BOARD_HEIGHT; i++) {
        mvaddstr(ORIGIN_ROW + i, ORIGIN_COL - 2, WALL);
        for (int j = 0; j < BOARD_WIDTH; j++) {
            mvaddstr(i+1,j*2+2, board[i][j] == 0 ? EMPTY : BLOCK);
        }
        mvaddstr(ORIGIN_ROW + i, ORIGIN_COL + BOARD_WIDTH * 2, WALL);
    }

}


void drawPiece(int type, int rotation, int posX, int posY) {
    for (int px = 0; px < 4; px++)
        for (int py = 0; py < 4; py++)
            if (tetromino[type][Rotate(px, py, rotation)] != 0)
                mvaddstr(
                    ORIGIN_ROW + posY + py,
                    ORIGIN_COL + (posX + px) * 2,
                    BLOCK
                );
}


bool canMove(int type, int rotation, int posX, int posY,
             const std::vector<std::vector<int>>& board) {
    for (int px = 0; px < 4; px++)
        for (int py = 0; py < 4; py++)
            if (tetromino[type][Rotate(px, py, rotation)] != 0) {
                int newRow = posY + py;
                int newCol = posX + px;

                // check floor
                if (newRow >= BOARD_HEIGHT) return false;

                // check walls
                if (newCol < 0 || newCol >= BOARD_WIDTH) return false;

                // check locked pieces
                if (board[newRow][newCol] != 0) return false;
            }
    return true;
}

int main() {
    initscr();
    nodelay(stdscr, TRUE);

    std::vector<std::vector<int>> board(BOARD_HEIGHT, std::vector<int>(BOARD_WIDTH, 0));

    int nCurrentPiece    = 0;
    int nCurrentRotation = 0;
    int nCurrentX        = BOARD_WIDTH / 2;
    int nCurrentY        = 0;
    int nTick            = 0;

    while (true) {
        // gravity
        nTick++;
        if (nTick >= 10) {
            nCurrentY++;
            nTick = 0;
        }

        erase();
        drawBoard(board);
        drawPiece(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY);
        refresh();
        napms(50);
    }

    endwin();
    return 0;
}


