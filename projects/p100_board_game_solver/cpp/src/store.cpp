#include "app.hpp"

GameState new_state() {
    GameState state;
    state.n = 0;
    state.tick = 0;
    state.consumed = 0;
    state.ready = false;
    return state;
}

void reset_state(GameState &state, int n) {
    state.n = n;
    state.cells.assign(static_cast<std::size_t>(n), 0);
    state.players.clear();
    state.history.clear();
    state.tick = 0;
    state.consumed = 0;
    state.ready = true;
}

bool is_ready(const GameState &state) {
    return state.ready && state.n > 0;
}

bool in_bounds(const GameState &state, int pos) {
    if (pos < 0 || pos >= state.n) {
        return false;
    }
    return true;
}

Player *get_player(GameState &state, const std::string &pid) {
    std::map<std::string, Player>::iterator it = state.players.find(pid);
    if (it == state.players.end()) {
        return NULL;
    }
    return &it->second;
}

int player_count(const GameState &state) {
    return static_cast<int>(state.players.size());
}

bool add_player(GameState &state, const std::string &pid, int pos, int res) {
    Player player;
    player.id = pid;
    player.pos = pos;
    player.res = res;
    player.score = 0;
    state.players[pid] = player;
    return true;
}

bool remove_player(GameState &state, const std::string &pid) {
    return state.players.erase(pid) > 0;
}

std::vector<std::string> sorted_ids(const GameState &state) {
    std::vector<std::string> ids;
    for (std::map<std::string, Player>::const_iterator it = state.players.begin();
         it != state.players.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

int cell_value(const GameState &state, int pos) {
    if (!in_bounds(state, pos)) {
        return 0;
    }
    return state.cells[static_cast<std::size_t>(pos)];
}

void set_cell(GameState &state, int pos, int value) {
    if (!in_bounds(state, pos)) {
        return;
    }
    if (value < 0) {
        value = 0;
    }
    if (value > MAX_CELL) {
        value = MAX_CELL;
    }
    state.cells[static_cast<std::size_t>(pos)] = value;
}

int collect_cell(GameState &state, int pos) {
    if (!in_bounds(state, pos)) {
        return 0;
    }
    int value = state.cells[static_cast<std::size_t>(pos)];
    state.cells[static_cast<std::size_t>(pos)] = 0;
    if (value > 0) {
        state.consumed += 1;
    }
    return value;
}

bool board_capacity_ok(int n) {
    if (n < 1 || n > MAX_BOARD) {
        return false;
    }
    return true;
}
