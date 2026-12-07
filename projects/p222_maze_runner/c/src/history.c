#include "app.h"

void history_init(History *history) {
    history->entries = (Entry *)malloc(sizeof(Entry) * MAX_HISTORY);
    history->count = 0;
}

void history_free(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
}

void history_clear(History *history) {
    history->count = 0;
}

void history_record(History *history, const Game *game, int cr, int cc, int ct) {
    if (history->entries == NULL) {
        return;
    }
    if (history->count >= MAX_HISTORY) {
        memmove(history->entries, history->entries + 1, sizeof(Entry) * (MAX_HISTORY - 1));
        history->count = MAX_HISTORY - 1;
    }
    Entry *entry = &history->entries[history->count];
    entry->pr = game->pr;
    entry->pc = game->pc;
    entry->score = game->score;
    entry->ticks = game->ticks;
    entry->moves = game->moves;
    entry->blocked = game->blocked;
    entry->completed = game->completed;
    entry->stars = game->stars;
    entry->tot_ticks = game->tot_ticks;
    entry->tot_moves = game->tot_moves;
    entry->tot_blocked = game->tot_blocked;
    entry->tot_stars = game->tot_stars;
    entry->cr = cr;
    entry->cc = cc;
    entry->ct = ct;
    history->count += 1;
}

bool history_undo(History *history, Game *game, char *out) {
    if (history->entries == NULL || history->count <= 0) {
        return false;
    }
    history->count -= 1;
    Entry entry = history->entries[history->count];
    game->pr = entry.pr;
    game->pc = entry.pc;
    game->score = entry.score;
    game->ticks = entry.ticks;
    game->moves = entry.moves;
    game->blocked = entry.blocked;
    game->completed = entry.completed;
    game->stars = entry.stars;
    game->tot_ticks = entry.tot_ticks;
    game->tot_moves = entry.tot_moves;
    game->tot_blocked = entry.tot_blocked;
    game->tot_stars = entry.tot_stars;
    if (entry.ct >= 0) {
        game_put(game, entry.cr, entry.cc, entry.ct);
    }
    out_clear(out);
    out_append(out, "UNDO ");
    out_append_int(out, game->pr);
    out_append(out, " ");
    out_append_int(out, game->pc);
    out_append(out, " ");
    out_append_int(out, game->score);
    out_append(out, " ");
    out_append_int(out, game->ticks);
    return true;
}
