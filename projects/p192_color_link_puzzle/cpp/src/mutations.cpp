#include "app.hpp"

string init_game(Game &game, const vector<string> &tokens) {
    if (!has_args(tokens, 2)) {
        return fail_code("ARGS");
    }
    vector<int> values;
    if (!parse_numbers(tokens, 2, values)) {
        return fail_code("ARG");
    }
    int rows = values[0];
    int cols = values[1];
    if (rows < 1 || rows > 10 || cols < 1 || cols > 10) {
        return fail_code("RANGE");
    }
    reset_game(game, rows, cols);
    return "OK INIT " + to_string(rows) + " " + to_string(cols);
}

string add_block(Game &game, const vector<string> &tokens) {
    if (!has_args(tokens, 3)) {
        return fail_code("ARGS");
    }
    vector<int> values;
    if (!parse_numbers(tokens, 3, values)) {
        return fail_code("ARG");
    }
    if (!game.initialized) {
        return fail_code("NOSTATE");
    }
    int row = values[0];
    int col = values[1];
    int color = values[2];
    if (row < 1 || row > game.rows || col < 1 || col > game.cols) {
        return fail_code("RANGE");
    }
    if (!is_color(color)) {
        return fail_code("COLOR");
    }
    if (get_cell(game, row - 1, col - 1) != 0) {
        return fail_code("OCCUPIED");
    }
    history_record(game);
    set_cell(game, row - 1, col - 1, color);
    game.adds += 1;
    return "OK ADD " + to_string(row) + " " + to_string(col) + " " + to_string(color);
}

int shortest_path(const Game &game, int r1, int c1, int r2, int c2) {
    vector<vector<int>> distance(game.rows, vector<int>(game.cols, -1));
    queue<pair<int, int>> pending;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    pending.push(make_pair(r1, c1));
    distance[r1][c1] = 0;
    while (!pending.empty()) {
        pair<int, int> current = pending.front();
        pending.pop();
        int row = current.first;
        int col = current.second;
        if (row == r2 && col == c2) {
            return distance[row][col];
        }
        for (int i = 0; i < 4; i += 1) {
            int nr = row + dr[i];
            int nc = col + dc[i];
            if (!inside(game, nr, nc)) {
                continue;
            }
            if (distance[nr][nc] != -1) {
                continue;
            }
            if (game.board[nr][nc] != 0 && !(nr == r2 && nc == c2)) {
                continue;
            }
            distance[nr][nc] = distance[row][col] + 1;
            pending.push(make_pair(nr, nc));
        }
    }
    return 0;
}

string link_blocks(Game &game, const vector<string> &tokens) {
    if (!has_args(tokens, 4)) {
        return fail_code("ARGS");
    }
    vector<int> values;
    if (!parse_numbers(tokens, 4, values)) {
        return fail_code("ARG");
    }
    if (!game.initialized) {
        return fail_code("NOSTATE");
    }
    int r1 = values[0];
    int c1 = values[1];
    int r2 = values[2];
    int c2 = values[3];
    if (r1 < 1 || r1 > game.rows || c1 < 1 || c1 > game.cols) {
        return fail_code("RANGE");
    }
    if (r2 < 1 || r2 > game.rows || c2 < 1 || c2 > game.cols) {
        return fail_code("RANGE");
    }
    if (r1 == r2 && c1 == c2) {
        return fail_code("SAME");
    }
    int a = get_cell(game, r1 - 1, c1 - 1);
    int b = get_cell(game, r2 - 1, c2 - 1);
    if (a == 0 || b == 0) {
        return fail_code("EMPTY");
    }
    if (a != b) {
        return fail_code("COLOR");
    }
    int steps = shortest_path(game, r1 - 1, c1 - 1, r2 - 1, c2 - 1);
    if (steps == 0) {
        return fail_code("NO_PATH");
    }
    history_record(game);
    int gain = 100 + 5 * a + 10 * (steps - 1);
    game.score += gain;
    game.moves += 1;
    game.links += 1;
    set_cell(game, r1 - 1, c1 - 1, 0);
    set_cell(game, r2 - 1, c2 - 1, 0);
    return "OK LINK " + to_string(r1) + " " + to_string(c1) + " " + to_string(r2) +
        " " + to_string(c2) + " " + to_string(a) + " " + to_string(steps) + " " +
        to_string(gain) + " " + to_string(game.score);
}
