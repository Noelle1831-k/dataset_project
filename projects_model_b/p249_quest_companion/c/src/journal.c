#include "common.h"

static QuestHistory *jrn_find(Journal *journal, const char *quest_id) {
    size_t index;
    for (index = 0; index < journal->count; ++index) {
        if (strcmp(journal->items[index].id, quest_id) == 0) {
            return &journal->items[index];
        }
    }
    return NULL;
}

static StatusCode jrn_ensure_entry(Journal *journal, const char *quest_id,
                                   QuestHistory **out, ErrCode *err) {
    QuestHistory *entry = jrn_find(journal, quest_id);
    if (entry != NULL) {
        *out = entry;
        return ST_OK;
    }
    if (journal->count == journal->capacity) {
        size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        QuestHistory *items = (QuestHistory *)realloc(
            journal->items, capacity * sizeof(QuestHistory));
        if (items == NULL) {
            return fail_with(err, "CMD");
        }
        journal->items = items;
        journal->capacity = capacity;
    }
    entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->id, sizeof(entry->id), "%s", quest_id);
    journal->count += 1;
    *out = entry;
    return ST_OK;
}

StatusCode jrn_record(Journal *journal, const Quest *quest, ErrCode *err) {
    QuestHistory *entry;
    StatusCode status = jrn_ensure_entry(journal, quest->id, &entry, err);
    if (status != ST_OK) {
        return status;
    }
    if (entry->count == entry->capacity) {
        size_t capacity = entry->capacity == 0 ? 4 : entry->capacity * 2;
        Quest *states = (Quest *)realloc(entry->states, capacity * sizeof(Quest));
        if (states == NULL) {
            return fail_with(err, "CMD");
        }
        entry->states = states;
        entry->capacity = capacity;
    }
    entry->states[entry->count] = *quest;
    entry->count += 1;
    return ST_OK;
}

size_t jrn_history_size(const Journal *journal, const char *quest_id) {
    size_t index;
    for (index = 0; index < journal->count; ++index) {
        if (strcmp(journal->items[index].id, quest_id) == 0) {
            return journal->items[index].count;
        }
    }
    return 0;
}

StatusCode jrn_rollback(Journal *journal, const char *quest_id, int64_t steps,
                        Quest *out, ErrCode *err) {
    QuestHistory *entry = jrn_find(journal, quest_id);
    if (entry == NULL || steps <= 0 || (size_t)steps >= entry->count) {
        return fail_with(err, "HISTORY");
    }
    entry->count -= (size_t)steps;
    *out = entry->states[entry->count - 1];
    return ST_OK;
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->count; ++index) {
        free(journal->items[index].states);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
