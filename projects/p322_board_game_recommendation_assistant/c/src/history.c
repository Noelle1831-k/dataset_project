#include "app.h"

void push_record(Store *store, const HistRecord *record) {
    int index = 0;
    if (store->hist_count >= MAX_HISTORY) {
        while (index + 1 < store->hist_count) {
            store->hist[index] = store->hist[index + 1];
            index += 1;
        }
        store->hist_count -= 1;
    }
    store->hist[store->hist_count] = *record;
    store->hist_count += 1;
}

static void restore_field(Game *game, int field, int old_int, const char *old_str) {
    if (field == F_NAME) {
        snprintf(game->name, NAME_BUF, "%s", old_str);
    } else if (field == F_MINP) {
        game->minp = old_int;
    } else if (field == F_MAXP) {
        game->maxp = old_int;
    } else if (field == F_DUR) {
        game->dur = old_int;
    } else if (field == F_CX) {
        game->cx = old_int;
    } else if (field == F_RATING) {
        game->rating = old_int;
    } else if (field == F_THEME) {
        snprintf(game->theme, THEME_BUF, "%s", old_str);
    }
}

static void undo_update(Store *store, const HistRecord *record) {
    Game *game = find_game(store, record->id);
    if (game == NULL) {
        return;
    }
    restore_field(game, record->field, record->old_int, record->old_str);
}

static void undo_pref(Store *store, const HistRecord *record) {
    store->pref_players = record->old_prefs[0];
    store->pref_dur = record->old_prefs[1];
    store->pref_cx = record->old_prefs[2];
    snprintf(store->pref_theme, THEME_BUF, "%s", record->old_theme);
}

void cmd_undo(Store *store, char **toks, int ntok, Out *out) {
    HistRecord record;
    char line[OUT_LINE_LEN];
    const char *kind_name = "pref";
    (void)toks;
    if (ntok != 1) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    if (store->hist_count == 0) {
        out_add(out, "ERR NO_HISTORY");
        return;
    }
    store->hist_count -= 1;
    record = store->hist[store->hist_count];
    if (record.kind == K_ADD) {
        remove_game(store, record.id);
        kind_name = "add";
    } else if (record.kind == K_DEL) {
        insert_game(store, &record.snapshot);
        kind_name = "del";
    } else if (record.kind == K_UPDATE) {
        undo_update(store, &record);
        kind_name = "update";
    } else if (record.kind == K_PREF) {
        undo_pref(store, &record);
        kind_name = "pref";
    }
    store->undos += 1;
    snprintf(line, sizeof line, "OK UNDO %s", kind_name);
    out_add(out, line);
}
