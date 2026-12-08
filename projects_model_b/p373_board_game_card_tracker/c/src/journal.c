#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->cap = 8;
    journal->len = 0;
    journal->items = (JournalEntry *)malloc(journal->cap * sizeof(JournalEntry));
    return journal->items == NULL ? ST_STATE : ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

static StatusCode ensure_space(Journal *journal) {
    if (journal->len < journal->cap) {
        return ST_OK;
    }
    size_t next = journal->cap * 2;
    JournalEntry *grown = (JournalEntry *)realloc(journal->items,
                                                  next * sizeof(JournalEntry));
    if (grown == NULL) {
        return ST_STATE;
    }
    journal->items = grown;
    journal->cap = next;
    return ST_OK;
}

StatusCode jrn_register(Journal *journal, const char *card_id) {
    StatusCode status = ensure_space(journal);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry *entry = &journal->items[journal->len++];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_REGISTER;
    strcpy(entry->card_id, card_id);
    return ST_OK;
}

StatusCode jrn_update(Journal *journal, const Card *card) {
    StatusCode status = ensure_space(journal);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry *entry = &journal->items[journal->len++];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_UPDATE;
    strcpy(entry->card_id, card->id);
    entry->card = *card;
    entry->has_card = true;
    return ST_OK;
}

StatusCode jrn_remove(Journal *journal, const Card *card) {
    StatusCode status = ensure_space(journal);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry *entry = &journal->items[journal->len++];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_REMOVE;
    strcpy(entry->card_id, card->id);
    entry->card = *card;
    entry->has_card = true;
    return ST_OK;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len;
}

StatusCode jrn_replay(Journal *journal, size_t steps, JournalEntry *out) {
    if (steps > journal->len) {
        return ST_STATE;
    }
    for (size_t index = 0; index < steps; index++) {
        out[index] = journal->items[journal->len - 1 - index];
    }
    journal->len -= steps;
    return ST_OK;
}
