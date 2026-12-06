#include "app.hpp"

Lines cmd_init(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int n = 0;
    if (!parse_positive(tokens[1], 1, MAX_BOARD, n)) {
        out.push_back("ERR RANGE");
        return out;
    }
    reset_state(state, n);
    out.push_back("OK INIT " + std::to_string(n));
    return out;
}

Lines cmd_seed(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    int pos = 0;
    if (!parse_positive(tokens[1], 0, state.n - 1, pos)) {
        out.push_back("ERR RANGE");
        return out;
    }
    int value = 0;
    if (!parse_positive(tokens[2], 0, MAX_CELL, value)) {
        out.push_back("ERR RANGE");
        return out;
    }
    int previous = cell_value(state, pos);
    HistoryEntry entry;
    entry.kind = "SEED";
    entry.id = "";
    entry.pos = 0;
    entry.res = 0;
    entry.score = 0;
    entry.cell = pos;
    entry.value = previous;
    state.history.push_back(entry);
    set_cell(state, pos, value);
    state.tick += 1;
    out.push_back("OK SEED " + std::to_string(pos) + " " + std::to_string(value));
    return out;
}

Lines cmd_add(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 4) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    const std::string pid = tokens[1];
    if (!is_identifier(pid)) {
        out.push_back("ERR ARG");
        return out;
    }
    int pos = 0;
    if (!parse_positive(tokens[2], 0, state.n - 1, pos)) {
        out.push_back("ERR RANGE");
        return out;
    }
    int res = 0;
    if (!parse_positive(tokens[3], 0, MAX_RESOURCE, res)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (get_player(state, pid) != NULL) {
        out.push_back("ERR DUP");
        return out;
    }
    add_player(state, pid, pos, res);
    HistoryEntry entry;
    entry.kind = "ADD";
    entry.id = pid;
    entry.pos = 0;
    entry.res = 0;
    entry.score = 0;
    entry.cell = 0;
    entry.value = 0;
    state.history.push_back(entry);
    state.tick += 1;
    out.push_back("OK ADD " + pid + " " + std::to_string(pos) + " " + std::to_string(res));
    return out;
}

Lines cmd_move(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    const std::string pid = tokens[1];
    if (!is_identifier(pid)) {
        out.push_back("ERR ARG");
        return out;
    }
    Player *player = get_player(state, pid);
    if (player == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    long long steps = 0;
    if (!parse_integer(tokens[2], steps)) {
        out.push_back("ERR ARG");
        return out;
    }
    long long magnitude = steps < 0 ? -steps : steps;
    if (steps == 0 || magnitude > MAX_STEPS) {
        out.push_back("ERR RANGE");
        return out;
    }
    int cost = static_cast<int>(magnitude) * 2;
    if (cost > player->res) {
        out.push_back("ERR RESOURCE");
        return out;
    }
    int target = clamp_int(player->pos + static_cast<int>(steps), 0, state.n - 1);
    int gain = cell_value(state, target);
    HistoryEntry entry;
    entry.kind = "MOVE";
    entry.id = pid;
    entry.pos = player->pos;
    entry.res = player->res;
    entry.score = player->score;
    entry.cell = target;
    entry.value = gain;
    state.history.push_back(entry);
    collect_cell(state, target);
    player->pos = target;
    player->res = player->res - cost;
    player->score = player->score + gain;
    state.tick += 1;
    out.push_back("OK MOVE " + pid + " " + std::to_string(target) + " " +
                  std::to_string(gain) + " " + std::to_string(player->res));
    return out;
}

Lines cmd_act(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    const std::string pid = tokens[1];
    if (!is_identifier(pid)) {
        out.push_back("ERR ARG");
        return out;
    }
    Player *player = get_player(state, pid);
    if (player == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    int gain = cell_value(state, player->pos);
    if (gain == 0) {
        out.push_back("ERR EMPTY");
        return out;
    }
    if (player->res < 1) {
        out.push_back("ERR RESOURCE");
        return out;
    }
    HistoryEntry entry;
    entry.kind = "ACT";
    entry.id = pid;
    entry.pos = player->pos;
    entry.res = player->res;
    entry.score = player->score;
    entry.cell = player->pos;
    entry.value = gain;
    state.history.push_back(entry);
    collect_cell(state, player->pos);
    player->res = player->res - 1;
    player->score = player->score + gain;
    state.tick += 1;
    out.push_back("OK ACT " + pid + " " + std::to_string(gain) + " " +
                  std::to_string(player->score));
    return out;
}
