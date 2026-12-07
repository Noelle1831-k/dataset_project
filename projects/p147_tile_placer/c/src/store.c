#include "app.h"

void store_reset(Store *st, int n) {
    st->n_players = n;
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            st->grid[r][c] = '.';
            st->owners[r][c] = 0;
        }
    }
    for (int pid = 0; pid <= MAX_PLAYERS; pid += 1) {
        st->scores[pid] = 0;
        st->counts[pid] = 0;
    }
    st->played = 0;
    st->undone = 0;
    st->hist_len = 0;
}

bool store_in_range(const Store *st, int r, int c) {
    (void)st;
    return r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE;
}

char store_cell(const Store *st, int r, int c) {
    return st->grid[r][c];
}

int store_owner(const Store *st, int r, int c) {
    return st->owners[r][c];
}

bool store_valid_pid(const Store *st, int pid) {
    return pid >= 1 && pid <= st->n_players;
}

void store_set_cell(Store *st, int r, int c, char tile, int pid) {
    st->grid[r][c] = tile;
    st->owners[r][c] = pid;
}

void store_clear_cell(Store *st, int r, int c) {
    st->grid[r][c] = '.';
    st->owners[r][c] = 0;
}

void store_bump(Store *st, int pid, int delta) {
    st->scores[pid] += delta;
}

int store_total_tiles(const Store *st) {
    int total = 0;
    for (int pid = 1; pid <= st->n_players; pid += 1) {
        total += st->counts[pid];
    }
    return total;
}

int store_best_score(const Store *st) {
    int best = 0;
    for (int pid = 1; pid <= st->n_players; pid += 1) {
        if (st->scores[pid] > best) {
            best = st->scores[pid];
        }
    }
    return best;
}

int store_score_sum(const Store *st) {
    int total = 0;
    for (int pid = 1; pid <= st->n_players; pid += 1) {
        total += st->scores[pid];
    }
    return total;
}

void store_cmd_init(Store *st, char **args, int argc, char *out) {
    if (argc != 1) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    int count = 0;
    if (!parse_int(args[0], &count)) {
        strcpy(out, "ERR BAD_ARGS");
        return;
    }
    if (count < 1 || count > MAX_PLAYERS) {
        strcpy(out, "ERR BAD_NUM");
        return;
    }
    store_reset(st, count);
    strcpy(out, "OK");
}

int store_cells_of(const Store *st, int pid, Cell *cells) {
    int count = 0;
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            if (st->owners[r][c] == pid) {
                cells[count].r = r;
                cells[count].c = c;
                cells[count].tile = st->grid[r][c];
                count += 1;
            }
        }
    }
    return count;
}
