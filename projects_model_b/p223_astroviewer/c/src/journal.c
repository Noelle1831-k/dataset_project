#include "common.h"

int jrn_init(Journal *journal) {
    journal->entries = (JournalEntry *)calloc((size_t)ASTRA_JOURNAL_LIMIT, sizeof(JournalEntry));
    if (journal->entries == NULL) {
        journal->count = 0;
        return -1;
    }
    journal->count = 0;
    return 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

static void jrn_push(Journal *journal, const JournalEntry *entry) {
    if (journal->count >= ASTRA_JOURNAL_LIMIT) {
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(JournalEntry) * (size_t)(ASTRA_JOURNAL_LIMIT - 1));
        journal->count = ASTRA_JOURNAL_LIMIT - 1;
    }
    journal->entries[journal->count] = *entry;
    journal->count += 1;
}

void jrn_record_insert(Journal *journal, const char *oid) {
    JournalEntry entry;
    memset(&entry, 0, sizeof entry);
    entry.action = 'A';
    memcpy(entry.oid, oid, strlen(oid) + 1);
    jrn_push(journal, &entry);
}

void jrn_record_patch(Journal *journal, const Entity *before) {
    JournalEntry entry;
    memset(&entry, 0, sizeof entry);
    entry.action = 'M';
    entry.has_before = 1;
    entry.before = *before;
    memcpy(entry.oid, before->oid, strlen(before->oid) + 1);
    jrn_push(journal, &entry);
}

void jrn_record_delete(Journal *journal, const Entity *before) {
    JournalEntry entry;
    memset(&entry, 0, sizeof entry);
    entry.action = 'D';
    entry.has_before = 1;
    entry.before = *before;
    memcpy(entry.oid, before->oid, strlen(before->oid) + 1);
    jrn_push(journal, &entry);
}

static void jrn_replay(Registry *reg, const JournalEntry *entry) {
    Fault scratch;
    Entity removed;
    fault_clear(&scratch);
    if (entry->action == 'A') {
        if (reg_get(reg, entry->oid) != NULL) {
            (void)reg_drop(reg, entry->oid, &removed, &scratch);
            (void)removed;
        }
    } else if (entry->action == 'M') {
        if (entry->has_before) {
            (void)reg_replace(reg, &entry->before, &scratch);
        }
    } else if (entry->action == 'D') {
        if (entry->has_before && reg_get_const(reg, entry->oid) == NULL) {
            (void)reg_insert(reg, &entry->before, &scratch);
        }
    }
}

StatusCode jrn_rollback(Registry *reg, Journal *journal, TokenList *tokens, Fault *fault) {
    static const char *const allowed[1] = {"n"};
    PairSet pairs;
    int64_t steps = 0;
    if (lex_parse_pairs(tokens, allowed, 1, &pairs, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_require_keys(&pairs, allowed, 1, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_int(pair_get(&pairs, "n"), 1, ASTRA_ROLLBACK_MAX, &steps, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (steps > (int64_t)journal->count) {
        fault_raise(fault, "ROLLBACK");
        return ST_BAD_ARG;
    }
    for (int64_t i = 0; i < steps; ++i) {
        journal->count -= 1;
        jrn_replay(reg, &journal->entries[journal->count]);
    }
    printf("OK ROLLBACK reverted=%" PRId64 " count=%d\n", steps, reg_size(reg));
    return ST_OK;
}
