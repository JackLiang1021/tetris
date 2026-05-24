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



int main() {
    initscr();
    nodelay(stdscr, TRUE);
    std::vector<std::vector<int>> board(BOARD_HEIGHT, std::vector<int>(BOARD_WIDTH, 0));



    while (true) {
        erase();
        drawBoard(board);
        refresh();
        napms(500);

    }

    endwin();
    return 0;
}


