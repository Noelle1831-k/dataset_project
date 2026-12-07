#include "app.h"

void journal_init(Journal *journal) {
    journal->count = 0;
}

void journal_push(Journal *journal, const char *kind, const char *target, const char *fid, int lo, int hi) {
    if (journal->count >= MAX_JOURNAL) {
        for (int i = 1; i < journal->count; i++) {
            journal->entries[i - 1] = journal->entries[i];
        }
        journal->count--;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->target, sizeof(entry->target), "%s", target);
    snprintf(entry->fid, sizeof(entry->fid), "%s", fid);
    entry->lo = lo;
    entry->hi = hi;
    journal->count++;
}

bool journal_pop(Journal *journal, JournalEntry *out) {
    if (journal->count == 0) {
        return false;
    }
    journal->count--;
    *out = journal->entries[journal->count];
    return true;
}

void undo_command(Store *store, Journal *journal) {
    if (journal->count == 0) {
        printf("ERR NOHIST\n");
        return;
    }
    JournalEntry last = journal->entries[journal->count - 1];
    if (strcmp(last.kind, "FILE") == 0) {
        if (store_has_tests(store, last.target)) {
            printf("ERR BUSY\n");
            return;
        }
        store_remove_file(store, last.target);
        journal_pop(journal, &last);
        printf("OK UNDO FILE %s\n", last.target);
        return;
    }
    if (strcmp(last.kind, "TEST") == 0) {
        TestCase removed;
        if (!store_remove_test(store, last.target, &removed)) {
            printf("ERR BUSY\n");
            return;
        }
        journal_pop(journal, &last);
        printf("OK UNDO TEST %s\n", last.target);
        return;
    }
    if (store_test(store, last.target) != NULL) {
        printf("ERR BUSY\n");
        return;
    }
    if (store_file(store, last.fid) == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (store->test_count >= MAX_TESTS) {
        printf("ERR FULL\n");
        return;
    }
    store_add_test(store, last.target, last.fid, last.lo, last.hi);
    journal_pop(journal, &last);
    printf("OK UNDO DROP %s\n", last.target);
}
