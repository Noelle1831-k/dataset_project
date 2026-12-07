#include "app.hpp"

using namespace std;

void finish_game(State &state) {
    if (state.active && state.steps > 0) {
        ScoreEntry entry;
        entry.game = state.game_id;
        entry.score = state.score;
        entry.steps = state.steps;
        state.leaderboard.push_back(entry);
    }
    state.active = false;
}

vector<string> cmd_init(State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    int size = 0;
    if (!parse_int(args[0], size)) {
        return {"ERR ARGS"};
    }
    if (size < GRID_MIN || size > GRID_MAX) {
        return {"ERR RANGE"};
    }
    if (state.has_game) {
        finish_game(state);
    }
    begin_game(state, size);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "INIT size=%d game=%d", state.size, state.game_id);
    return {string(buffer)};
}

vector<string> cmd_offer(State &state, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR ARGS"};
    }
    if (!state.has_game || !state.active) {
        return {"ERR NO_GAME"};
    }
    vector<string> lines;
    for (int slot = 0; slot < 3; ++slot) {
        int index = offer_index(state, slot);
        string body;
        for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
            if (i > 0) {
                body += ";";
            }
            body += to_string(PIECE_CELLS[index][i][0]) + "," +
                    to_string(PIECE_CELLS[index][i][1]);
        }
        lines.push_back("PIECE " + to_string(slot) + " " + string(piece_name(index)) + " " + body);
    }
    lines.push_back("END OFFERS");
    return lines;
}

ClearResult clear_lines(State &state) {
    ClearResult result;
    result.removed = 0;
    for (int r = 0; r < state.size; ++r) {
        bool filled = true;
        for (int c = 0; c < state.size; ++c) {
            if (state.grid[r][c] == 0) {
                filled = false;
                break;
            }
        }
        if (filled) {
            result.rows.push_back(r);
        }
    }
    for (int c = 0; c < state.size; ++c) {
        bool filled = true;
        for (int r = 0; r < state.size; ++r) {
            if (state.grid[r][c] == 0) {
                filled = false;
                break;
            }
        }
        if (filled) {
            result.cols.push_back(c);
        }
    }
    for (size_t i = 0; i < result.rows.size(); ++i) {
        int r = result.rows[i];
        for (int c = 0; c < state.size; ++c) {
            if (state.grid[r][c] != 0) {
                state.grid[r][c] = 0;
                result.removed += 1;
            }
        }
    }
    for (size_t i = 0; i < result.cols.size(); ++i) {
        int c = result.cols[i];
        for (int r = 0; r < state.size; ++r) {
            if (state.grid[r][c] != 0) {
                state.grid[r][c] = 0;
                result.removed += 1;
            }
        }
    }
    return result;
}

vector<string> cmd_place(State &state, const vector<string> &args) {
    if (!state.has_game || !state.active) {
        return {"ERR NO_GAME"};
    }
    if (args.size() != 3) {
        return {"ERR ARGS"};
    }
    int slot = 0;
    int row = 0;
    int col = 0;
    if (!parse_int(args[0], slot) || !parse_int(args[1], row) || !parse_int(args[2], col)) {
        return {"ERR ARGS"};
    }
    if (slot < 0 || slot >= 3) {
        return {"ERR NO_OFFER"};
    }
    int index = offer_index(state, slot);
    int height = 0;
    int width = 0;
    piece_span(index, height, width);
    if (row < 0 || col < 0 || row + height > state.size || col + width > state.size) {
        return {"ERR RANGE"};
    }
    for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
        if (state.grid[row + PIECE_CELLS[index][i][0]][col + PIECE_CELLS[index][i][1]] != 0) {
            return {"ERR OVERLAP"};
        }
    }
    take_snapshot(state);
    for (int i = 0; i < PIECE_LENGTHS[index]; ++i) {
        state.grid[row + PIECE_CELLS[index][i][0]][col + PIECE_CELLS[index][i][1]] = 1;
    }
    ClearResult cleared = clear_lines(state);
    int lines = static_cast<int>(cleared.rows.size() + cleared.cols.size());
    int gain = PIECE_LENGTHS[index] + lines * (10 * state.size) + lines * lines * 3;
    state.score += gain;
    state.steps += 1;
    state.seq_pos += 1;
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "PLACED rows=%d cols=%d gain=%d score=%d steps=%d",
             static_cast<int>(cleared.rows.size()), static_cast<int>(cleared.cols.size()),
             gain, state.score, state.steps);
    vector<string> out = {string(buffer)};
    if (count_filled(state) >= state.size * state.size) {
        finish_game(state);
        snprintf(buffer, sizeof(buffer), "GAMEOVER game=%d score=%d", state.game_id, state.score);
        out.push_back(string(buffer));
    }
    return out;
}
