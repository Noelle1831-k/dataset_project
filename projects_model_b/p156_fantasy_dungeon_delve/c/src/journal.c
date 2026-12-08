#include "common.h"

void jrn_init(Journal *jrn) {
    size_t cells = (size_t)MAX_ENTITIES * (size_t)JOURNAL_LIMIT;
    jrn->slots = (JournalEntry *)calloc(cells, sizeof(JournalEntry));
    memset(jrn->counts, 0, sizeof(jrn->counts));
    jrn->counter = 0;
}

void jrn_free(Journal *jrn) {
    free(jrn->slots);
    jrn->slots = NULL;
    memset(jrn->counts, 0, sizeof(jrn->counts));
    jrn->counter = 0;
}

static JournalEntry *jrn_base(Journal *jrn, int idx) {
    return jrn->slots + ((size_t)idx * (size_t)JOURNAL_LIMIT);
}

void jrn_record(Journal *jrn, int idx, const char *op, const Dungeon *snap) {
    JournalEntry *base = NULL;
    int count = 0;
    if (jrn->slots == NULL || idx < 0 || idx >= MAX_ENTITIES) {
        return;
    }
    base = jrn_base(jrn, idx);
    count = jrn->counts[idx];
    if (count >= JOURNAL_LIMIT) {
        memmove(base, base + 1, sizeof(JournalEntry) * (size_t)(JOURNAL_LIMIT - 1));
        count = JOURNAL_LIMIT - 1;
    }
    jrn->counter += 1;
    base[count].seq = jrn->counter;
    strncpy(base[count].op, op, (size_t)(OP_CAP - 1));
    base[count].op[OP_CAP - 1] = '\0';
    base[count].snap = *snap;
    jrn->counts[idx] = count + 1;
}

bool jrn_pop(Journal *jrn, int idx, JournalEntry *out) {
    JournalEntry *base = NULL;
    int count = 0;
    if (jrn->slots == NULL || idx < 0 || idx >= MAX_ENTITIES) {
        return false;
    }
    count = jrn->counts[idx];
    if (count <= 0) {
        return false;
    }
    base = jrn_base(jrn, idx);
    *out = base[count - 1];
    jrn->counts[idx] = count - 1;
    return true;
}

int jrn_size(const Journal *jrn, int idx) {
    if (jrn->slots == NULL || idx < 0 || idx >= MAX_ENTITIES) {
        return 0;
    }
    return jrn->counts[idx];
}

const JournalEntry *jrn_at(const Journal *jrn, int idx, int pos) {
    if (jrn->slots == NULL || idx < 0 || idx >= MAX_ENTITIES) {
        return NULL;
    }
    if (pos < 0 || pos >= jrn->counts[idx]) {
        return NULL;
    }
    return jrn->slots + ((size_t)idx * (size_t)JOURNAL_LIMIT) + pos;
}
