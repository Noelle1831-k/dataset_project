#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
    journal->seq = 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
    journal->seq = 0;
}

int64_t jrn_record(Journal *journal, const char *op, const char *bid, const Book *before) {
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
        JournalEntry *grown = (JournalEntry *)realloc(journal->entries, next * sizeof(JournalEntry));
        if (grown == NULL) {
            return -1;
        }
        journal->entries = grown;
        journal->cap = next;
    }
    journal->seq++;
    JournalEntry *entry = &journal->entries[journal->len];
    memset(entry, 0, sizeof(*entry));
    entry->seq = journal->seq;
    memcpy(entry->op, op, strlen(op) + 1);
    memcpy(entry->bid, bid, strlen(bid) + 1);
    if (before != NULL) {
        entry->has_before = true;
        entry->before = *before;
    }
    journal->len++;
    return journal->seq;
}

size_t jrn_pending(const Journal *journal) {
    return journal->len;
}

StatusCode jrn_replay(Journal *journal, Registry *reg, int64_t steps, int64_t *applied, LineBuf *out) {
    if (journal->len == 0) {
        return ST_EMPTY;
    }
    *applied = 0;
    while (*applied < steps && journal->len > 0) {
        JournalEntry entry = journal->entries[journal->len - 1];
        journal->len--;
        if (strcmp(entry.op, "REGISTER") == 0) {
            if (reg_find(reg, entry.bid) != NULL) {
                Book dropped;
                reg_remove(reg, entry.bid, &dropped);
            }
        } else if (strcmp(entry.op, "REMOVE") == 0) {
            if (entry.has_before && reg_find(reg, entry.bid) == NULL) {
                reg_add(reg, &entry.before);
            }
        } else if (strcmp(entry.op, "UPDATE") == 0) {
            if (entry.has_before && reg_find(reg, entry.bid) != NULL) {
                reg_replace(reg, &entry.before);
            }
        }
        lines_pushf(out, "UNDO %" PRIi64 "|%s|%s", entry.seq, entry.op, entry.bid);
        *applied += 1;
    }
    return ST_OK;
}
