/* LIFO undo log storing inverse snapshots for every mutation. */

#include "app.h"

static void push_entry(App *app, int kind, const char *pid, const Chord *chords, int n) {
    HistEntry *entry;
    int i;
    if (app->hist_count >= MAX_HISTORY) {
        for (i = 1; i < MAX_HISTORY; ++i) {
            app->hist[i - 1] = app->hist[i];
        }
        app->hist_count = MAX_HISTORY - 1;
    }
    entry = &app->hist[app->hist_count];
    memset(entry, 0, sizeof(HistEntry));
    entry->kind = kind;
    strcpy(entry->id, pid);
    entry->n = n;
    if (n > 0) {
        memcpy(entry->chords, chords, sizeof(Chord) * (size_t)n);
    }
    app->hist_count += 1;
}

void hist_record_load(App *app, const char *pid) {
    push_entry(app, 0, pid, NULL, 0);
}

void hist_record_edit(App *app, const char *pid, const Chord *chords, int n) {
    push_entry(app, 1, pid, chords, n);
}

void hist_undo(App *app) {
    HistEntry entry;
    if (app->hist_count == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    app->hist_count -= 1;
    entry = app->hist[app->hist_count];
    if (entry.kind == 0) {
        store_remove(app, entry.id);
        printf("OK UNDO LOAD %s\n", entry.id);
        return;
    }
    if (store_set_chords(app, entry.id, entry.chords, entry.n)) {
        printf("OK UNDO EDIT %s\n", entry.id);
        return;
    }
    printf("ERR EMPTY\n");
}
