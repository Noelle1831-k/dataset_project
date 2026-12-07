/* Undo / redo journal built from full-tile snapshots. */

#include "app.h"

static void set_kind(Entry *entry, const char *kind) {
    int i = 0;
    while (kind[i] != '\0' && i < 15) {
        entry->kind[i] = kind[i];
        i += 1;
    }
    entry->kind[i] = '\0';
}

void history_init(History *hist) {
    hist->depth = 0;
    hist->rdepth = 0;
}

void history_record(History *hist, const char *kind, const Snapshot *before,
                    const Snapshot *after) {
    Entry entry;
    int i = 0;
    memset(&entry, 0, sizeof(entry));
    set_kind(&entry, kind);
    entry.before = *before;
    entry.after = *after;
    if (hist->depth >= HIST_MAX) {
        i = 1;
        while (i < HIST_MAX) {
            hist->undo_stack[i - 1] = hist->undo_stack[i];
            i += 1;
        }
        hist->depth -= 1;
    }
    hist->undo_stack[hist->depth] = entry;
    hist->depth += 1;
    hist->rdepth = 0;
}

static Entry invert_entry(const Entry *entry) {
    Entry flipped;
    flipped = *entry;
    flipped.before = entry->after;
    flipped.after = entry->before;
    return flipped;
}

int history_take_undo(History *hist, Entry *out) {
    Entry entry;
    if (hist->depth <= 0) {
        return 0;
    }
    hist->depth -= 1;
    entry = hist->undo_stack[hist->depth];
    hist->redo_stack[hist->rdepth] = entry;
    hist->rdepth += 1;
    *out = invert_entry(&entry);
    return 1;
}

int history_take_redo(History *hist, Entry *out) {
    Entry entry;
    if (hist->rdepth <= 0) {
        return 0;
    }
    hist->rdepth -= 1;
    entry = hist->redo_stack[hist->rdepth];
    hist->undo_stack[hist->depth] = entry;
    hist->depth += 1;
    *out = entry;
    return 1;
}

void history_apply(Store *st, const Entry *entry) {
    if (entry->after.has) {
        store_put(st, &entry->after.tile);
        return;
    }
    if (entry->before.has) {
        store_drop(st, entry->before.tile.tid);
    }
}
