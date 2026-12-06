#include "app.hpp"

static void restore_cell(GameState &state, const HistoryEntry &entry) {
    set_cell(state, entry.cell, entry.value);
    if (entry.value > 0 && state.consumed > 0) {
        state.consumed -= 1;
    }
}

static Lines undo_add(GameState &state, const HistoryEntry &entry) {
    Lines out;
    if (remove_player(state, entry.id)) {
        out.push_back("OK UNDO ADD " + entry.id);
    } else {
        out.push_back("ERR NOTFOUND");
    }
    return out;
}

static Lines undo_seed(GameState &state, const HistoryEntry &entry) {
    Lines out;
    set_cell(state, entry.cell, entry.value);
    out.push_back("OK UNDO SEED " + std::to_string(entry.cell));
    return out;
}

static Lines undo_move(GameState &state, const HistoryEntry &entry) {
    Lines out;
    Player *player = get_player(state, entry.id);
    if (player == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    player->pos = entry.pos;
    player->res = entry.res;
    player->score = entry.score;
    restore_cell(state, entry);
    out.push_back("OK UNDO MOVE " + entry.id);
    return out;
}

static Lines undo_act(GameState &state, const HistoryEntry &entry) {
    Lines out;
    Player *player = get_player(state, entry.id);
    if (player == NULL) {
        out.push_back("ERR NOTFOUND");
        return out;
    }
    player->score = entry.score;
    player->res = player->res + 1;
    restore_cell(state, entry);
    out.push_back("OK UNDO ACT " + entry.id);
    return out;
}

Lines cmd_undo(GameState &state, const Lines &tokens) {
    Lines out;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!is_ready(state)) {
        out.push_back("ERR NOBOARD");
        return out;
    }
    if (state.history.empty()) {
        out.push_back("ERR NOHIST");
        return out;
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    state.tick += 1;
    if (entry.kind == "ADD") {
        return undo_add(state, entry);
    }
    if (entry.kind == "SEED") {
        return undo_seed(state, entry);
    }
    if (entry.kind == "MOVE") {
        return undo_move(state, entry);
    }
    if (entry.kind == "ACT") {
        return undo_act(state, entry);
    }
    out.push_back("ERR SYNTAX");
    return out;
}
