#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

static bool jrn_reserve(Journal *journal) {
    if (journal->len < journal->cap) {
        return true;
    }
    size_t next_cap = journal->cap == 0 ? 8 : journal->cap * 2;
    JournalEntry *grown = realloc(journal->items,
                                  next_cap * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->items = grown;
    journal->cap = next_cap;
    return true;
}

bool jrn_record_add(Journal *journal, const Route *route) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->items[journal->len];
    entry->op = J_ADD;
    entry->route = *route;
    entry->id[0] = '\0';
    journal->len += 1;
    return true;
}

bool jrn_record_update(Journal *journal, const Route *route) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->items[journal->len];
    entry->op = J_UPDATE;
    entry->route = *route;
    entry->id[0] = '\0';
    journal->len += 1;
    return true;
}

bool jrn_record_remove(Journal *journal, const char *id) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->items[journal->len];
    entry->op = J_REMOVE;
    strcpy(entry->id, id);
    journal->len += 1;
    return true;
}

size_t jrn_version(const Journal *journal) {
    return journal->len;
}

StatusCode jrn_restore(Registry *registry, Journal *journal, int64_t target) {
    if (target < 0 || (size_t)target > journal->len) {
        return ST_VERSION;
    }
    Registry rebuilt;
    reg_init(&rebuilt);
    for (size_t index = 0; index < (size_t)target; ++index) {
        const JournalEntry *entry = &journal->items[index];
        if (entry->op == J_REMOVE) {
            reg_remove(&rebuilt, entry->id);
        } else {
            reg_upsert(&rebuilt, &entry->route);
        }
    }
    reg_free(registry);
    *registry = rebuilt;
    journal->len = (size_t)target;
    return ST_OK;
}
