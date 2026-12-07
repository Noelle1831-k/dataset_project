#include "app.h"

static void restore_field(Leg *leg, const Leg *snapshot, const char *field) {
    if (strcmp(field, "name") == 0) {
        copy_text(leg->name, sizeof(leg->name), snapshot->name);
        return;
    }
    if (strcmp(field, "mode") == 0) {
        copy_text(leg->mode, sizeof(leg->mode), snapshot->mode);
        return;
    }
    if (strcmp(field, "start") == 0) {
        leg->start = snapshot->start;
        return;
    }
    if (strcmp(field, "end") == 0) {
        leg->end = snapshot->end;
        return;
    }
    if (strcmp(field, "dist") == 0) {
        leg->dist = snapshot->dist;
        return;
    }
    leg->cost = snapshot->cost;
}

static void apply_inverse(Store *st, const HistoryEntry *entry, const char **kind) {
    Leg *leg = NULL;
    *kind = entry->kind;
    if (strcmp(entry->kind, "add") == 0) {
        store_remove(st, entry->id);
        return;
    }
    if (strcmp(entry->kind, "update") == 0) {
        leg = store_need(st, entry->id);
        if (leg != NULL) {
            restore_field(leg, &entry->snapshot, entry->field);
        }
        return;
    }
    store_insert(st, &entry->snapshot);
}

int undo_last(Store *st) {
    HistoryEntry entry;
    const char *kind = NULL;
    if (st->hist_count <= 0) {
        return app_error_code("EMPTY");
    }
    entry = st->history[st->hist_count - 1];
    st->hist_count -= 1;
    apply_inverse(st, &entry, &kind);
    printf("OK UNDO %s %s %d\n", kind, entry.id, st->count);
    return 1;
}
