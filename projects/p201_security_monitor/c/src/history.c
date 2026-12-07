#include "app.h"

void journal_init(Journal *journal) {
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void journal_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

static void journal_push(Journal *journal, const JournalEntry *entry) {
    if (journal->len == journal->cap) {
        int cap = journal->cap == 0 ? 16 : journal->cap * 2;
        JournalEntry *grown = realloc(journal->items, (size_t)cap * sizeof(JournalEntry));
        if (grown == NULL) {
            return;
        }
        journal->items = grown;
        journal->cap = cap;
    }
    journal->items[journal->len] = *entry;
    journal->len += 1;
    if (journal->len > HISTORY_LIMIT) {
        int pos = 0;
        while (pos + 1 < journal->len) {
            journal->items[pos] = journal->items[pos + 1];
            pos += 1;
        }
        journal->len -= 1;
    }
}

void journal_add(Journal *journal, const Flow *flow) {
    JournalEntry entry;
    snprintf(entry.op, sizeof(entry.op), "ADD");
    entry.id = flow->id;
    entry.bytes = flow->bytes;
    entry.flags = flow->flags;
    entry.snapshot = *flow;
    journal_push(journal, &entry);
}

void journal_update(Journal *journal, int id, long long bytes, int flags) {
    JournalEntry entry;
    snprintf(entry.op, sizeof(entry.op), "UPD");
    entry.id = id;
    entry.bytes = bytes;
    entry.flags = flags;
    make_flow(&entry.snapshot, id, "", "", 0, bytes, flags);
    journal_push(journal, &entry);
}

void journal_delete(Journal *journal, const Flow *flow) {
    JournalEntry entry;
    snprintf(entry.op, sizeof(entry.op), "DEL");
    entry.id = flow->id;
    entry.bytes = flow->bytes;
    entry.flags = flow->flags;
    entry.snapshot = *flow;
    journal_push(journal, &entry);
}

void journal_undo(Journal *journal, Store *store, UndoResult *out) {
    out->error[0] = '\0';
    out->op[0] = '\0';
    out->id = 0;
    out->score = 0;
    if (journal->len == 0) {
        snprintf(out->error, sizeof(out->error), "ERR UNDO");
        return;
    }
    journal->len -= 1;
    JournalEntry entry = journal->items[journal->len];
    snprintf(out->op, sizeof(out->op), "%s", entry.op);
    out->id = entry.id;
    if (strcmp(entry.op, "ADD") == 0) {
        store_remove(store, entry.id);
        return;
    }
    if (strcmp(entry.op, "UPD") == 0) {
        Flow *flow = store_get(store, entry.id);
        if (flow == NULL) {
            snprintf(out->error, sizeof(out->error), "ERR NOENT");
            return;
        }
        flow->bytes = entry.bytes;
        flow->flags = entry.flags;
        out->score = risk_score(flow);
        return;
    }
    Flow *existing = store_get(store, entry.id);
    if (existing == NULL) {
        store_insert(store, &entry.snapshot);
        out->score = risk_score(&entry.snapshot);
    } else {
        out->score = risk_score(existing);
    }
}
