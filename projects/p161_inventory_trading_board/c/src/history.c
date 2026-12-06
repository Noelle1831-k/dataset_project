#include "app.h"

void history_init(History *history) {
    memset(history, 0, sizeof(History));
}

void history_clear(History *history) {
    int i = 0;
    while (i < history->depth) {
        snapshot_free(&history->items[i]);
        i++;
    }
    history->depth = 0;
}

bool snapshot_capture(Snapshot *snap, const GameState *state) {
    memset(snap, 0, sizeof(Snapshot));
    snap->player_count = state->player_count;
    snap->listing_count = state->listing_count;
    snap->next_trade = state->next_trade;
    snap->trade_count = state->trade_count;
    snap->volume = state->volume;
    if (state->player_count > 0) {
        size_t bytes = sizeof(Player) * (size_t)state->player_count;
        snap->players = (Player *)malloc(bytes);
        if (snap->players == NULL) {
            return false;
        }
        memcpy(snap->players, state->players, bytes);
    }
    if (state->listing_count > 0) {
        size_t bytes = sizeof(Listing) * (size_t)state->listing_count;
        snap->listings = (Listing *)malloc(bytes);
        if (snap->listings == NULL) {
            free(snap->players);
            snap->players = NULL;
            return false;
        }
        memcpy(snap->listings, state->listings, bytes);
    }
    return true;
}

void snapshot_free(Snapshot *snap) {
    free(snap->players);
    free(snap->listings);
    snap->players = NULL;
    snap->listings = NULL;
    snap->player_count = 0;
    snap->listing_count = 0;
}

void state_restore(GameState *state, const Snapshot *snap) {
    state->player_count = snap->player_count;
    state->listing_count = snap->listing_count;
    state->next_trade = snap->next_trade;
    state->trade_count = snap->trade_count;
    state->volume = snap->volume;
    if (snap->player_count > 0) {
        memcpy(state->players, snap->players,
               sizeof(Player) * (size_t)snap->player_count);
    }
    if (snap->listing_count > 0) {
        memcpy(state->listings, snap->listings,
               sizeof(Listing) * (size_t)snap->listing_count);
    }
}

void history_record(History *history, const GameState *state) {
    if (history->depth >= MAX_HISTORY) {
        return;
    }
    Snapshot snap;
    if (!snapshot_capture(&snap, state)) {
        return;
    }
    history->items[history->depth] = snap;
    history->depth++;
}

void cmd_undo(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap) {
    if (argc != 2) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    ll count = 0;
    if (!bounded_int(tokens[1], 0, 1000000, &count)) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    if (count > (ll)board->history.depth) {
        output_set(out, cap, "ERR RANGE");
        return;
    }
    ll steps = 0;
    while (steps < count) {
        int index = board->history.depth - 1;
        Snapshot *snap = &board->history.items[index];
        state_restore(&board->state, snap);
        snapshot_free(snap);
        board->history.depth--;
        steps++;
    }
    snprintf(out, cap, "OK UNDO %lld", count);
}
