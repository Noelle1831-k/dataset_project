#include "common.h"

void jrn_init(Journal *jrn) {
    memset(jrn, 0, sizeof(Journal));
}

void jrn_record(Journal *jrn, const char *kind, const Member *before, const Member *after) {
    if (jrn->count >= JOURNAL_LIMIT) {
        memmove(&jrn->records[0], &jrn->records[1],
                sizeof(JournalEntry) * (size_t)(JOURNAL_LIMIT - 1));
        jrn->count = JOURNAL_LIMIT - 1;
    }
    JournalEntry *entry = &jrn->records[jrn->count];
    memset(entry, 0, sizeof(JournalEntry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    if (before != NULL) {
        entry->before = *before;
        entry->has_before = true;
    }
    if (after != NULL) {
        entry->after = *after;
        entry->has_after = true;
    }
    jrn->count++;
    jrn->seq++;
}

int jrn_depth(const Journal *jrn) {
    return jrn->count;
}

bool jrn_empty(const Journal *jrn) {
    return jrn->count == 0;
}

const char *jrn_peek(const Journal *jrn) {
    if (jrn->count == 0) {
        return "-";
    }
    return jrn->records[jrn->count - 1].kind;
}

int jrn_undo(Journal *jrn, Registry *reg, int steps, char *last, size_t last_size) {
    int done = 0;
    snprintf(last, last_size, "-");
    while (done < steps && jrn->count > 0) {
        JournalEntry *entry = &jrn->records[jrn->count - 1];
        if (strcmp(entry->kind, "REGISTER") == 0 && entry->has_after) {
            reg_discard(reg, entry->after.ident);
        } else if (strcmp(entry->kind, "UPDATE") == 0 && entry->has_before) {
            reg_replace(reg, &entry->before);
        } else if (strcmp(entry->kind, "REMOVE") == 0 && entry->has_before) {
            reg_restore(reg, &entry->before);
        }
        snprintf(last, last_size, "%s", entry->kind);
        jrn->count--;
        done++;
    }
    return done;
}
