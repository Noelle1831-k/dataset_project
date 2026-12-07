#include "app.h"

void push_snapshot(Game *game) {
    if (game->snapshot_count >= MAX_SNAPSHOTS) {
        return;
    }
    Snapshot *snap = &game->snapshots[game->snapshot_count];
    for (int r = 0; r < game->rows; r += 1) {
        for (int c = 0; c < game->cols; c += 1) {
            snap->board[r][c] = game->board[r][c];
        }
    }
    snap->score = game->score;
    snap->moves = game->moves;
    snap->total_cleared = game->total_cleared;
    snap->max_combo = game->max_combo;
    strcpy(snap->status, game->status);
    snap->valid_swaps = game->valid_swaps;
    snap->invalid_swaps = game->invalid_swaps;
    for (int i = 0; i < COLOR_COUNT; i += 1) {
        snap->color_counts[i] = game->color_counts[i];
    }
    snap->fill_id = game->fill_id;
    snap->cascade_len = game->cascade_count;
    game->snapshot_count += 1;
}

void discard_last(Game *game) {
    if (game->snapshot_count > 0) {
        game->snapshot_count -= 1;
    }
}

int undo(Game *game) {
    if (game->snapshot_count <= 0) {
        return 0;
    }
    Snapshot snap = game->snapshots[game->snapshot_count - 1];
    game->snapshot_count -= 1;
    for (int r = 0; r < game->rows; r += 1) {
        for (int c = 0; c < game->cols; c += 1) {
            game->board[r][c] = snap.board[r][c];
        }
    }
    game->score = snap.score;
    game->moves = snap.moves;
    game->total_cleared = snap.total_cleared;
    game->max_combo = snap.max_combo;
    strcpy(game->status, snap.status);
    game->valid_swaps = snap.valid_swaps;
    game->invalid_swaps = snap.invalid_swaps;
    for (int i = 0; i < COLOR_COUNT; i += 1) {
        game->color_counts[i] = snap.color_counts[i];
    }
    game->fill_id = snap.fill_id;
    game->cascade_count = snap.cascade_len;
    return 1;
}

void record_cascade(Game *game, int move_no, int combo, int cleared, int gain) {
    if (game->cascade_count >= MAX_RECORDS) {
        return;
    }
    CascadeRecord *record = &game->cascades[game->cascade_count];
    record->move = move_no;
    record->combo = combo;
    record->cleared = cleared;
    record->gain = gain;
    game->cascade_count += 1;
}
