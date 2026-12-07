#include "app.hpp"

Store::Store() {
    reset(0);
}

void Store::reset(int n) {
    n_players = n;
    grid.assign(BOARD_SIZE, vector<char>(BOARD_SIZE, '.'));
    owners.assign(BOARD_SIZE, vector<int>(BOARD_SIZE, 0));
    scores.assign(n + 1, 0);
    counts.assign(n + 1, 0);
    played = 0;
    undone = 0;
    history.clear();
}

bool Store::in_range(int r, int c) const {
    return r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE;
}

char Store::cell(int r, int c) const {
    return grid[r][c];
}

int Store::owner(int r, int c) const {
    return owners[r][c];
}

bool Store::valid_pid(int pid) const {
    return pid >= 1 && pid <= n_players;
}

void Store::set_cell(int r, int c, char tile, int pid) {
    grid[r][c] = tile;
    owners[r][c] = pid;
}

void Store::clear_cell(int r, int c) {
    grid[r][c] = '.';
    owners[r][c] = 0;
}

void Store::bump(int pid, int delta) {
    scores[pid] += delta;
}

int Store::total_tiles() const {
    int total = 0;
    for (int pid = 1; pid <= n_players; pid += 1) {
        total += counts[pid];
    }
    return total;
}

int Store::best_score() const {
    int best = 0;
    for (int pid = 1; pid <= n_players; pid += 1) {
        if (scores[pid] > best) {
            best = scores[pid];
        }
    }
    return best;
}

int Store::score_sum() const {
    int total = 0;
    for (int pid = 1; pid <= n_players; pid += 1) {
        total += scores[pid];
    }
    return total;
}

string Store::cmd_init(const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    int count = 0;
    if (!parse_int(args[0], count)) {
        return "ERR BAD_ARGS";
    }
    if (count < 1 || count > 6) {
        return "ERR BAD_NUM";
    }
    reset(count);
    return "OK";
}

vector<Cell> Store::cells_of(int pid) const {
    vector<Cell> cells;
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            if (owners[r][c] == pid) {
                Cell item;
                item.r = r;
                item.c = c;
                item.tile = grid[r][c];
                cells.push_back(item);
            }
        }
    }
    return cells;
}
