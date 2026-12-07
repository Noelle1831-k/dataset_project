#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    jrn_init(journal);
}

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

static StatusCode jrn_ensure(Journal *journal) {
    size_t next;
    JournalEntry *grown;
    if (journal->count < journal->capacity) {
        return ST_OK;
    }
    next = journal->capacity == 0 ? 16 : journal->capacity * 2;
    grown = (JournalEntry *)realloc(journal->entries,
                                    next * sizeof(JournalEntry));
    if (grown == NULL) {
        return ST_STATE;
    }
    journal->entries = grown;
    journal->capacity = next;
    return ST_OK;
}

StatusCode jrn_record(Journal *journal, const EngineState *state,
                      const DomItem *before, const char *sku) {
    StatusCode status = jrn_ensure(journal);
    JournalEntry *entry;
    if (status != ST_OK) {
        return status;
    }
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    strcpy(entry->sku, sku);
    entry->existed = before != NULL;
    if (before != NULL) {
        entry->item = *before;
    }
    entry->cash = state->cash;
    entry->revenue = state->revenue;
    entry->cogs = state->cogs;
    entry->demand = state->demand;
    entry->filled = state->filled;
    entry->stockouts = state->stockouts;
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, Engine *engine, int64_t steps) {
    int64_t count;
    if (steps <= 0 || (size_t)steps > journal->count) {
        return ST_ROLLBACK;
    }
    for (count = 0; count < steps; ++count) {
        JournalEntry entry = journal->entries[journal->count - 1];
        StatusCode status = ST_OK;
        journal->count -= 1;
        if (entry.existed) {
            status = reg_put(&engine->registry, &entry.item);
            if (status != ST_OK) {
                return status;
            }
        } else {
            reg_remove(&engine->registry, entry.sku);
        }
        engine->state.cash = entry.cash;
        engine->state.revenue = entry.revenue;
        engine->state.cogs = entry.cogs;
        engine->state.demand = entry.demand;
        engine->state.filled = entry.filled;
        engine->state.stockouts = entry.stockouts;
    }
    return ST_OK;
}
