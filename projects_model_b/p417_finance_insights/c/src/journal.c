#include "common.h"

enum { J_ACCOUNT = 0, J_RECORD, J_UPDATE, J_REMOVE };

static JournalEntry *next_entry(Journal *journal) {
    if (journal->count >= MAX_JOURNAL) return NULL;
    JournalEntry *entry = &journal->entries[journal->count++];
    memset(entry, 0, sizeof(*entry));
    return entry;
}

void jrn_record_account(Journal *journal, const char *id) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->action = J_ACCOUNT;
    strcpy(entry->txn_id, id);
}

void jrn_record_txn(Journal *journal, const char *id) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->action = J_RECORD;
    strcpy(entry->txn_id, id);
}

void jrn_record_update(Journal *journal, const Txn *txn) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->action = J_UPDATE;
    entry->txn_id[0] = '\0';
    strcpy(entry->txn_id, txn->txn_id);
    entry->old_amount = txn->amount;
    strcpy(entry->old_category, txn->category);
}

void jrn_record_remove(Journal *journal, const Txn *txn) {
    JournalEntry *entry = next_entry(journal);
    if (entry == NULL) return;
    entry->action = J_REMOVE;
    entry->txn = *txn;
}

int jrn_rollback(Journal *journal, Registry *registry, int steps) {
    for (int i = 0; i < steps; i++) {
        JournalEntry entry = journal->entries[--journal->count];
        if (entry.action == J_ACCOUNT) {
            reg_drop_account(registry, entry.txn_id);
        } else if (entry.action == J_RECORD) {
            Txn removed;
            reg_remove_txn(registry, entry.txn_id, &removed);
        } else if (entry.action == J_UPDATE) {
            reg_revise_txn(registry, entry.txn_id, entry.old_amount, entry.old_category);
        } else if (entry.action == J_REMOVE) {
            reg_add_txn(registry, &entry.txn);
        }
    }
    return journal->count;
}
