/* Undo stack: record action inverses and replay them in LIFO order. */

#include "app.h"

void push_spawn(Game *game, int id) {
    if (game->hist_count >= MAX_HISTORY) {
        return;
    }
    HistoryRec *record = &game->history[game->hist_count];
    record->kind = 1;
    record->id = id;
    record->hp = 0;
    record->shots = 0;
    record->hits = 0;
    record->score = 0;
    record->gscore = game->score;
    record->gshots = game->shots;
    record->ghits = game->hits;
    game->hist_count += 1;
}

void push_shot(Game *game, const Target *target) {
    if (game->hist_count >= MAX_HISTORY) {
        return;
    }
    HistoryRec *record = &game->history[game->hist_count];
    record->kind = 2;
    record->id = target->id;
    record->hp = target->hp;
    record->shots = target->shots;
    record->hits = target->hits;
    record->score = target->score;
    record->gscore = game->score;
    record->gshots = game->shots;
    record->ghits = game->hits;
    game->hist_count += 1;
}

void cmd_undo(Game *game, const Toks *toks, Lines *out) {
    if (!game->ready) {
        lines_err(out, "NO_INIT");
        return;
    }
    if (toks->count != 1) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    if (game->hist_count == 0) {
        lines_err(out, "EMPTY_STACK");
        return;
    }
    game->hist_count -= 1;
    HistoryRec record = game->history[game->hist_count];
    if (record.kind == 1) {
        remove_target(game, record.id);
        lines_add(out, "OK UNDO SPAWN %d", record.id);
        return;
    }
    Target *target = find_target(game, record.id);
    if (target == NULL) {
        lines_err(out, "NO_TARGET");
        return;
    }
    target->hp = record.hp;
    target->shots = record.shots;
    target->hits = record.hits;
    target->score = record.score;
    game->score = record.gscore;
    game->shots = record.gshots;
    game->hits = record.ghits;
    lines_add(out, "OK UNDO SHOT %d", record.id);
}
