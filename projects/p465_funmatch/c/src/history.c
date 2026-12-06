#include "app.h"

void take_snapshot(const Game *game, Snapshot *snap) {
    memset(snap, 0, sizeof(Snapshot));
    memcpy(snap->state, game->state, sizeof(game->state));
    snap->score = game->score;
    snap->moves = game->moves;
    snap->matches = game->matches;
    snap->streak = game->streak;
    snap->best = game->best;
    snap->pending = game->pending;
    memcpy(snap->status, game->status, sizeof(game->status));
}

void push_history(Game *game) {
    if (game->history_count >= MAX_HISTORY) {
        memmove(&game->history[0], &game->history[1], (size_t)(MAX_HISTORY - 1) * sizeof(Snapshot));
        game->history_count = MAX_HISTORY - 1;
    }
    take_snapshot(game, &game->history[game->history_count]);
    game->history_count += 1;
}

int restore_history(Game *game) {
    Snapshot snap;
    if (game->history_count == 0) {
        return 0;
    }
    game->history_count -= 1;
    snap = game->history[game->history_count];
    memcpy(game->state, snap.state, sizeof(game->state));
    game->score = snap.score;
    game->moves = snap.moves;
    game->matches = snap.matches;
    game->streak = snap.streak;
    game->best = snap.best;
    game->pending = snap.pending;
    memcpy(game->status, snap.status, sizeof(game->status));
    return 1;
}
