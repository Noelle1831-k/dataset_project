#include "app.hpp"

string cmd_query(Store &st, const vector<string> &args) {
    int count = static_cast<int>(args.size());
    if (count < 1 || count > 2) {
        return "ERR BAD_ARGS";
    }
    int pid = parse_pid(args[0]);
    if (!st.valid_pid(pid)) {
        return "ERR BAD_PID";
    }
    if (st.n_players == 0) {
        return "ERR NO_INIT";
    }
    char wanted = '.';
    bool use_filter = false;
    if (count == 2) {
        int value = 0;
        if (!parse_tile(args[1], wanted, value)) {
            return "ERR BAD_TILE";
        }
        use_filter = true;
    }
    vector<Cell> cells = st.cells_of(pid);
    vector<Cell> kept;
    for (size_t i = 0; i < cells.size(); i += 1) {
        if (!use_filter || cells[i].tile == wanted) {
            kept.push_back(cells[i]);
        }
    }
    string body = "-";
    if (!kept.empty()) {
        body = "";
        for (size_t i = 0; i < kept.size(); i += 1) {
            if (i > 0) {
                body += ";";
            }
            body += to_string(kept[i].r) + "," + to_string(kept[i].c) + ":";
            body.push_back(kept[i].tile);
        }
    }
    return "QUERY P" + to_string(pid) + " " + to_string(st.counts[pid]) + " "
        + to_string(st.scores[pid]) + " " + body;
}

string cmd_state(Store &st, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    if (st.n_players == 0) {
        return "ERR NO_INIT";
    }
    string result;
    for (int r = 0; r < BOARD_SIZE; r += 1) {
        if (r > 0) {
            result.push_back('\n');
        }
        result += "ROW " + to_string(r) + " ";
        for (int c = 0; c < BOARD_SIZE; c += 1) {
            result.push_back(st.grid[r][c]);
        }
    }
    return result;
}

void scan_component(const Store &st, int r, int c, vector<vector<bool> > &visited,
                    vector<pair<int, int> > &found) {
    char letter = st.cell(r, c);
    vector<pair<int, int> > stack;
    stack.push_back(make_pair(r, c));
    visited[r][c] = true;
    while (!stack.empty()) {
        pair<int, int> cur = stack.back();
        stack.pop_back();
        found.push_back(cur);
        for (int d = 0; d < 4; d += 1) {
            int nr = cur.first + DIRS[d][0];
            int nc = cur.second + DIRS[d][1];
            if (!st.in_range(nr, nc)) {
                continue;
            }
            if (visited[nr][nc]) {
                continue;
            }
            if (st.cell(nr, nc) != letter) {
                continue;
            }
            visited[nr][nc] = true;
            stack.push_back(make_pair(nr, nc));
        }
    }
}
