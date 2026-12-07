#include "common.h"

static const char *const EASY_GRID[9] = {
    "530070000", "600195000", "098000060", "800060003", "400803001",
    "700020006", "060000280", "000419005", "000080079"
};
static const char *const MEDIUM_GRID[9] = {
    "000260701", "680070090", "190004500", "820100040", "004602900",
    "050003028", "009300074", "040050036", "703018000"
};
static const char *const HARD_GRID[9] = {
    "000000907", "000420180", "000705026", "800904000", "040000000",
    "000038000", "000600000", "000000000", "000000000"
};

const char *difficulty_text(const char *difficulty) {
    if (strcmp(difficulty, "MEDIUM") == 0) return "medium";
    if (strcmp(difficulty, "HARD") == 0) return "hard";
    return "easy";
}

int dom_in_bounds(int row, int col) {
    return row >= 1 && row <= SUDOKU_SIZE && col >= 1 && col <= SUDOKU_SIZE;
}

int dom_valid_symbol(int value) {
    return value >= 1 && value <= SUDOKU_SIZE;
}

void dom_build_cells(const char *difficulty, Cell cells[SUDOKU_CELLS]) {
    const char *const *rows = EASY_GRID;
    if (strcmp(difficulty, "MEDIUM") == 0) rows = MEDIUM_GRID;
    else if (strcmp(difficulty, "HARD") == 0) rows = HARD_GRID;
    for (int row = 1; row <= SUDOKU_SIZE; ++row) {
        for (int col = 1; col <= SUDOKU_SIZE; ++col) {
            int index = (row - 1) * SUDOKU_SIZE + (col - 1);
            int value = rows[row - 1][col - 1] - '0';
            cells[index].row = row;
            cells[index].col = col;
            cells[index].value = value;
            cells[index].given = value != 0;
        }
    }
}
