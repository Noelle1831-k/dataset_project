#include "app.h"

void history_push(Level *level) {
    if (level->hcount >= MAX_HISTORY) {
        memmove(&level->history[0], &level->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Snapshot));
        level->hcount = MAX_HISTORY - 1;
    }
    Snapshot *snapshot = &level->history[level->hcount];
    memcpy(snapshot->grid, level->grid, sizeof(level->grid));
    snapshot->px = level->px;
    snapshot->py = level->py;
    snapshot->status = level->status;
    snapshot->moves = level->moves;
    snapshot->score = level->score;
    snapshot->stars = level->stars;
    snapshot->traps = level->traps;
    level->hcount += 1;
}

int history_undo(Level *level) {
    if (level->hcount == 0) {
        return 0;
    }
    Snapshot *snapshot = &level->history[level->hcount - 1];
    memcpy(level->grid, snapshot->grid, sizeof(level->grid));
    level->px = snapshot->px;
    level->py = snapshot->py;
    level->status = snapshot->status;
    level->moves = snapshot->moves;
    level->score = snapshot->score;
    level->stars = snapshot->stars;
    level->traps = snapshot->traps;
    level->hcount -= 1;
    return 1;
}
