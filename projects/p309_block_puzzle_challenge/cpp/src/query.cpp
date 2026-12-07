#include "app.hpp"

using namespace std;

string mask_line(const State &state, int row) {
    string mask;
    for (int c = 0; c < state.size; ++c) {
        mask += state.grid[row][c] != 0 ? '#' : '.';
    }
    return mask;
}

vector<string> cmd_state(State &state, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    if (!state.has_game) {
        return {"ERR NO_GAME"};
    }
    vector<string> lines;
    lines.push_back("GRID " + to_string(state.size));
    for (int r = 0; r < state.size; ++r) {
        lines.push_back("ROW " + to_string(r) + " " + mask_line(state, r));
    }
    char buffer[160];
    snprintf(buffer, sizeof(buffer), "STATE size=%d score=%d steps=%d filled=%d game=%d active=%d",
             state.size, state.score, state.steps, count_filled(state), state.game_id,
             state.active ? 1 : 0);
    lines.push_back(string(buffer));
    return lines;
}

vector<string> cmd_cell(State &state, const vector<string> &args) {
    if (!state.has_game) {
        return {"ERR NO_GAME"};
    }
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    int row = 0;
    int col = 0;
    if (!parse_int(args[0], row) || !parse_int(args[1], col)) {
        return {"ERR ARGS"};
    }
    if (row < 0 || col < 0 || row >= state.size || col >= state.size) {
        return {"ERR RANGE"};
    }
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "CELL %d %d %d", row, col, state.grid[row][col] != 0 ? 1 : 0);
    return {string(buffer)};
}

void piece_span(int index, int &height, int &width) {
    height = 0;
    width = 0;
    for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
        if (PIECE_CELLS[index][i][0] > height) {
            height = PIECE_CELLS[index][i][0];
        }
        if (PIECE_CELLS[index][i][1] > width) {
            width = PIECE_CELLS[index][i][1];
        }
    }
    height += 1;
    width += 1;
}
