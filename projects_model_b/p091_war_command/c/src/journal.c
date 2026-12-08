/* Bounded pre-mutation snapshots and rollback replay. */
#include "common.h"

void jrn_init(Journal *journal, int limit) {
    journal->count = 0;
    journal->cap = 0;
    journal->limit = limit <= 0 ? 32 : limit;
    journal->items = NULL;
}

static void jrn_free_snapshot(Snapshot *snapshot) {
    free(snapshot->units);
    snapshot->units = NULL;
    snapshot->count = 0;
}

void jrn_clear(Journal *journal) {
    for (int index = 0; index < journal->count; index += 1) {
        jrn_free_snapshot(&journal->items[index]);
    }
    journal->count = 0;
}

void jrn_free(Journal *journal) {
    jrn_clear(journal);
    free(journal->items);
    journal->items = NULL;
    journal->cap = 0;
}

void jrn_record(Journal *journal, const World *world, const Registry *reg) {
    Snapshot snapshot;
    if (journal->count == journal->cap) {
        int next = journal->cap == 0 ? 8 : journal->cap * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->items,
                                               sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        journal->items = grown;
        journal->cap = next;
    }
    snapshot.world = *world;
    snapshot.count = reg_count(reg);
    snapshot.units = NULL;
    if (snapshot.count > 0) {
        snapshot.units = (Unit *)malloc(sizeof(Unit) * (size_t)snapshot.count);
        if (snapshot.units == NULL) {
            return;
        }
        for (int index = 0; index < snapshot.count; index += 1) {
            snapshot.units[index] = *reg_at((Registry *)reg, index);
        }
    }
    journal->items[journal->count] = snapshot;
    journal->count += 1;
    while (journal->count > journal->limit) {
        jrn_free_snapshot(&journal->items[0]);
        if (journal->count > 1) {
            memmove(&journal->items[0], &journal->items[1],
                    sizeof(Snapshot) * (size_t)(journal->count - 1));
        }
        journal->count -= 1;
    }
}

int jrn_restore_last(Journal *journal, long long steps, World *world, Registry *reg) {
    int index;
    Snapshot *saved;
    if (steps < 1 || steps > (long long)journal->count) {
        return 0;
    }
    index = journal->count - (int)steps;
    saved = &journal->items[index];
    *world = saved->world;
    reg_restore(reg, saved->units, saved->count);
    for (int pos = index; pos < journal->count; pos += 1) {
        jrn_free_snapshot(&journal->items[pos]);
    }
    journal->count = index;
    return 1;
}

void jrn_rollback(Journal *journal, const Parsed *parsed, World *world,
                  Registry *reg, Result *out) {
    const char *required[] = {"steps"};
    long long steps = 0;
    if (!world->initialized) {
        res_error(out, "NO_INIT");
        return;
    }
    if (lex_require_keys(parsed, required, 1, NULL, 0) != NULL) {
        res_error(out, "SYNTAX");
        return;
    }
    if (!lex_parse_int(lex_get(parsed, "steps"), 1, 32, &steps)) {
        res_error(out, "BAD_ARG");
        return;
    }
    if (!jrn_restore_last(journal, steps, world, reg)) {
        res_error(out, "HISTORY");
        return;
    }
    snprintf(out->text, sizeof out->text,
             "OK ROLLBACK steps=%lld tick=%lld units=%d",
             steps, world->tick, reg_count(reg));
    out->ok = 1;
}
