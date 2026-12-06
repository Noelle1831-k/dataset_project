#include "app.h"

bool history_push(GameState *state, const HistoryEntry *entry) {
    if (state->history_count == state->history_cap) {
        int cap = state->history_cap == 0 ? 16 : state->history_cap * 2;
        HistoryEntry *next = (HistoryEntry *)realloc(state->history, sizeof(HistoryEntry) * (size_t)cap);
        if (next == NULL) {
            return false;
        }
        state->history = next;
        state->history_cap = cap;
    }
    state->history[state->history_count] = *entry;
    state->history_count += 1;
    return true;
}

static void restore_cell(GameState *state, const HistoryEntry *entry) {
    set_cell(state, entry->cell, entry->value);
    if (entry->value > 0 && state->consumed > 0) {
        state->consumed -= 1;
    }
}

static void undo_add(GameState *state, const HistoryEntry *entry) {
    if (remove_player(state, entry->id)) {
        printf("OK UNDO ADD %s\n", entry->id);
    } else {
        printf("ERR NOTFOUND\n");
    }
}

static void undo_seed(GameState *state, const HistoryEntry *entry) {
    set_cell(state, entry->cell, entry->value);
    printf("OK UNDO SEED %d\n", entry->cell);
}

static void undo_move(GameState *state, const HistoryEntry *entry) {
    Player *player = get_player(state, entry->id);
    if (player == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    player->pos = entry->pos;
    player->res = entry->res;
    player->score = entry->score;
    restore_cell(state, entry);
    printf("OK UNDO MOVE %s\n", entry->id);
}

static void undo_act(GameState *state, const HistoryEntry *entry) {
    Player *player = get_player(state, entry->id);
    if (player == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    player->score = entry->score;
    player->res = player->res + 1;
    restore_cell(state, entry);
    printf("OK UNDO ACT %s\n", entry->id);
}

void cmd_undo(GameState *state, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    if (state->history_count == 0) {
        printf("ERR NOHIST\n");
        return;
    }
    HistoryEntry entry = state->history[state->history_count - 1];
    state->history_count -= 1;
    state->tick += 1;
    if (entry.kind == KIND_ADD) {
        undo_add(state, &entry);
        return;
    }
    if (entry.kind == KIND_SEED) {
        undo_seed(state, &entry);
        return;
    }
    if (entry.kind == KIND_MOVE) {
        undo_move(state, &entry);
        return;
    }
    if (entry.kind == KIND_ACT) {
        undo_act(state, &entry);
        return;
    }
    printf("ERR SYNTAX\n");
}
