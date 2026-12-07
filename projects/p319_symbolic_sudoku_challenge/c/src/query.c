#include "app.h"

static int PEERS[CELLS][20];
static int PEER_COUNT[CELLS];
static bool PEERS_READY = false;

static void add_peer(int idx, int other) {
    if (other == idx) {
        return;
    }
    for (int i = 0; i < PEER_COUNT[idx]; i += 1) {
        if (PEERS[idx][i] == other) {
            return;
        }
    }
    if (PEER_COUNT[idx] < 20) {
        PEERS[idx][PEER_COUNT[idx]] = other;
        PEER_COUNT[idx] += 1;
    }
}

void query_init(void) {
    if (PEERS_READY) {
        return;
    }
    for (int idx = 0; idx < CELLS; idx += 1) {
        int row = idx / SIZE;
        int col = idx % SIZE;
        for (int other = 0; other < SIZE; other += 1) {
            add_peer(idx, row * SIZE + other);
            add_peer(idx, other * SIZE + col);
        }
        int box_row = (row / 3) * 3;
        int box_col = (col / 3) * 3;
        for (int dr = 0; dr < 3; dr += 1) {
            for (int dc = 0; dc < 3; dc += 1) {
                add_peer(idx, (box_row + dr) * SIZE + box_col + dc);
            }
        }
    }
    PEERS_READY = true;
}

int candidate_values(const int *cells, int idx, int *values) {
    query_init();
    int count = 0;
    for (int symbol = 1; symbol <= 9; symbol += 1) {
        bool legal = true;
        for (int i = 0; i < PEER_COUNT[idx]; i += 1) {
            if (cells[PEERS[idx][i]] == symbol) {
                legal = false;
                break;
            }
        }
        if (legal) {
            values[count] = symbol;
            count += 1;
        }
    }
    return count;
}

bool has_conflict(const int *cells, int idx, int symbol) {
    query_init();
    for (int i = 0; i < PEER_COUNT[idx]; i += 1) {
        if (cells[PEERS[idx][i]] == symbol) {
            return true;
        }
    }
    return false;
}

int candidate_total(const Board *board) {
    int total = 0;
    int values[9];
    for (int idx = 0; idx < CELLS; idx += 1) {
        if (board->cells[idx] == 0) {
            total += candidate_values(board->cells, idx, values);
        }
    }
    return total;
}

void check_status(const Board *board, char *buf, size_t cap) {
    int conflicts = count_conflicts(board->cells);
    int empties = CELLS - filled_count(board);
    if (conflicts > 0) {
        snprintf(buf, cap, "CHECK invalid empties=%d conflicts=%d", empties, conflicts);
    } else if (empties == 0) {
        snprintf(buf, cap, "CHECK ok complete");
    } else {
        snprintf(buf, cap, "CHECK incomplete empties=%d conflicts=0", empties);
    }
}

bool is_complete(const Board *board) {
    return filled_count(board) == CELLS && count_conflicts(board->cells) == 0;
}
