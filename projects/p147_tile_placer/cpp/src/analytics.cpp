#include "app.hpp"

int run_through(const Store &st, int r, int c, char tile, int dr, int dc) {
    int total = 1;
    int nr = r + dr;
    int nc = c + dc;
    while (st.in_range(nr, nc) && st.cell(nr, nc) == tile) {
        total += 1;
        nr += dr;
        nc += dc;
    }
    nr = r - dr;
    nc = c - dc;
    while (st.in_range(nr, nc) && st.cell(nr, nc) == tile) {
        total += 1;
        nr -= dr;
        nc -= dc;
    }
    return total;
}

int place_gain(const Store &st, int r, int c, char tile, int value) {
    int gain = value;
    for (int d = 0; d < 4; d += 1) {
        int nr = r + DIRS[d][0];
        int nc = c + DIRS[d][1];
        if (!st.in_range(nr, nc)) {
            continue;
        }
        char other = st.cell(nr, nc);
        if (other == '.') {
            continue;
        }
        if (other == tile) {
            gain += 2;
        } else {
            gain += 1;
        }
    }
    int horizontal = run_through(st, r, c, tile, 0, 1);
    if (horizontal >= 3) {
        gain += 3 * horizontal;
    }
    int vertical = run_through(st, r, c, tile, 1, 0);
    if (vertical >= 3) {
        gain += 3 * vertical;
    }
    return gain;
}

int trunc_div(int num, int den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

string cmd_stats(Store &st, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    if (st.n_players == 0) {
        return "ERR NO_INIT";
    }
    int mean = trunc_div(st.score_sum(), st.n_players);
    return "STATS " + to_string(st.total_tiles()) + " " + to_string(st.played)
        + " " + to_string(st.undone) + " " + to_string(st.best_score()) + " "
        + to_string(mean);
}
