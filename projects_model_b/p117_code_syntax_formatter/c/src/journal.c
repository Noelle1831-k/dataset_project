#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

static int find_slot(const Journal *journal, const char *ident) {
    for (int index = 0; index < journal->count; index += 1) {
        if (strcmp(journal->ids[index], ident) == 0) {
            return index;
        }
    }
    return -1;
}

void jrn_record(Journal *journal, const Document *document) {
    int slot = find_slot(journal, document->ident);
    if (slot < 0) {
        if (journal->count >= MAX_DOCS) {
            return;
        }
        slot = journal->count;
        journal->count += 1;
        strncpy(journal->ids[slot], document->ident, MAX_ID);
        journal->ids[slot][MAX_ID] = '\0';
        journal->slots[slot].count = 0;
    }
    History *history = &journal->slots[slot];
    if (history->count >= MAX_HISTORY) {
        for (int index = 0; index + 1 < history->count; index += 1) {
            history->items[index] = history->items[index + 1];
        }
        history->count -= 1;
    }
    dom_clone(document, &history->items[history->count]);
    history->count += 1;
}

StatusCode jrn_rewind(Journal *journal, const char *ident, int steps, Document *out) {
    int slot = find_slot(journal, ident);
    if (slot < 0 || steps < 1 || journal->slots[slot].count < steps) {
        return ST_RANGE;
    }
    History *history = &journal->slots[slot];
    Document target;
    memset(&target, 0, sizeof(target));
    for (int count = 0; count < steps; count += 1) {
        target = history->items[history->count - 1];
        history->count -= 1;
    }
    dom_clone(&target, out);
    return ST_OK;
}

void jrn_forget(Journal *journal, const char *ident) {
    int slot = find_slot(journal, ident);
    if (slot < 0) {
        return;
    }
    for (int index = slot; index + 1 < journal->count; index += 1) {
        memcpy(journal->ids[index], journal->ids[index + 1], sizeof(journal->ids[index]));
        journal->slots[index] = journal->slots[index + 1];
    }
    journal->count -= 1;
}

int jrn_depth(const Journal *journal, const char *ident) {
    int slot = find_slot(journal, ident);
    return slot < 0 ? 0 : journal->slots[slot].count;
}
