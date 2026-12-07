#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

static void jrn_push(Journal *journal, const char *action,
                     const Entity *before, const Entity *after) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count++];
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    if (before != NULL) {
        entry->before = *before;
    } else {
        memset(&entry->before, 0, sizeof(entry->before));
    }
    if (after != NULL) {
        entry->after = *after;
    } else {
        memset(&entry->after, 0, sizeof(entry->after));
    }
}

void jrn_record_add(Journal *journal, const Entity *entity) {
    jrn_push(journal, "add", NULL, entity);
}

void jrn_record_update(Journal *journal, const Entity *before, const Entity *after) {
    jrn_push(journal, "update", before, after);
}

void jrn_record_remove(Journal *journal, const Entity *entity) {
    jrn_push(journal, "remove", entity, NULL);
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Registry *registry, Journal *journal, int steps) {
    int done = 0;
    while (done < steps && journal->count > 0) {
        JournalEntry *entry = &journal->entries[journal->count - 1];
        journal->count -= 1;
        if (strcmp(entry->action, "add") == 0) {
            reg_remove(registry, entry->after.id);
        } else if (strcmp(entry->action, "remove") == 0) {
            reg_add(registry, &entry->before);
        } else {
            reg_replace(registry, &entry->before);
        }
        done += 1;
    }
    return done;
}
