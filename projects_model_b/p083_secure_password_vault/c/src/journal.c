#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->count = 0;
}

static void jrn_append(Journal *jrn, int kind, const Entry *entry) {
    if (jrn->count >= JRN_CAP) return;
    jrn->records[jrn->count].kind = kind;
    jrn->records[jrn->count].saved = *entry;
    jrn->count += 1;
}

void jrn_note_register(Journal *jrn, const Entry *entry) {
    jrn_append(jrn, 0, entry);
}

void jrn_note_update(Journal *jrn, const Entry *before) {
    jrn_append(jrn, 1, before);
}

void jrn_note_remove(Journal *jrn, const Entry *before) {
    jrn_append(jrn, 2, before);
}

int jrn_size(const Journal *jrn) {
    return jrn->count;
}

int jrn_rollback(Journal *jrn, Registry *reg, int64_t steps) {
    int applied = 0;
    while (applied < steps && jrn->count > 0) {
        jrn->count -= 1;
        int kind = jrn->records[jrn->count].kind;
        Entry saved = jrn->records[jrn->count].saved;
        if (kind == 0) reg_drop(reg, saved.ident);
        else if (kind == 1) reg_replace(reg, &saved);
        else reg_restore(reg, &saved);
        applied += 1;
    }
    return applied;
}
