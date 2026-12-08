#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->blocks);
    snapshot->blocks = NULL;
    snapshot->count = 0;
}

void jrn_clear(Journal *journal) {
    int i;
    for (i = 0; i < journal->depth; i++) snap_free(&journal->items[i]);
    free(journal->items);
    journal->items = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

bool jrn_record(Game *game) {
    Snapshot snapshot;
    int i;
    snapshot.level = game->level;
    snapshot.rows = game->rows;
    snapshot.cols = game->cols;
    snapshot.count = game->registry.count;
    snapshot.blocks = NULL;
    if (snapshot.count > 0) {
        snapshot.blocks = (Block *)malloc((size_t)snapshot.count * sizeof(Block));
        if (snapshot.blocks == NULL) return false;
        for (i = 0; i < snapshot.count; i++) snapshot.blocks[i] = game->registry.items[i];
    }
    if (game->journal.depth >= game->journal.capacity) {
        int next = game->journal.capacity == 0 ? 16 : game->journal.capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(game->journal.items, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) { snap_free(&snapshot); return false; }
        game->journal.items = grown;
        game->journal.capacity = next;
    }
    game->journal.items[game->journal.depth++] = snapshot;
    return true;
}

bool jrn_undo(Game *game, const Args *args, char *out, size_t cap, Error *err) {
    int steps, actual, done;
    if (!lex_opt_int(args, "steps", 1, &steps, err)) return false;
    if (steps < 1 || steps > 100) { err_set(err, "BOUNDS"); return false; }
    if (game->journal.depth == 0) { err_set(err, "EMPTY"); return false; }
    actual = steps < game->journal.depth ? steps : game->journal.depth;
    for (done = 0; done < actual; done++) {
        Snapshot snapshot = game->journal.items[--game->journal.depth];
        if (!reg_restore(&game->registry, snapshot.blocks, snapshot.count)) {
            snap_free(&snapshot);
            err_set(err, "ARG");
            return false;
        }
        snap_free(&snapshot);
    }
    snprintf(out, cap, "OK UNDO steps=%d remaining=%d level=%d coverage=%d target=%d",
             actual, game->journal.depth, game->level, reg_coverage(&game->registry),
             game->rows * game->cols);
    return true;
}
