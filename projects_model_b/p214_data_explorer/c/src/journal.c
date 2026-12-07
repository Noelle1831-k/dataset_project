#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_destroy(Journal *journal) {
    free(journal->entries);
    memset(journal, 0, sizeof(*journal));
}

static bool jrn_reserve(Journal *journal) {
    if (journal->count < journal->capacity) {
        return true;
    }
    int next_capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
    JournalEntry *resized = (JournalEntry *)realloc(
        journal->entries, (size_t)next_capacity * sizeof(JournalEntry));
    if (resized == NULL) {
        return false;
    }
    journal->entries = resized;
    journal->capacity = next_capacity;
    return true;
}

bool jrn_record_register(Journal *journal, const char *dataset_id) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_REGISTER;
    snprintf(entry->dataset_id, sizeof(entry->dataset_id), "%s", dataset_id);
    journal->count += 1;
    return true;
}

bool jrn_record_append(Journal *journal, const char *dataset_id, const char *key) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_APPEND;
    snprintf(entry->dataset_id, sizeof(entry->dataset_id), "%s", dataset_id);
    snprintf(entry->key, sizeof(entry->key), "%s", key);
    journal->count += 1;
    return true;
}

bool jrn_record_update(Journal *journal, const char *dataset_id, const char *key,
                       int64_t old_value, const char *old_tag) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_UPDATE;
    snprintf(entry->dataset_id, sizeof(entry->dataset_id), "%s", dataset_id);
    snprintf(entry->key, sizeof(entry->key), "%s", key);
    entry->old_value = old_value;
    snprintf(entry->old_tag, sizeof(entry->old_tag), "%s", old_tag);
    journal->count += 1;
    return true;
}

bool jrn_record_remove(Journal *journal, const char *dataset_id, const char *key,
                       int64_t value, const char *tag) {
    if (!jrn_reserve(journal)) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = JRN_REMOVE;
    snprintf(entry->dataset_id, sizeof(entry->dataset_id), "%s", dataset_id);
    snprintf(entry->key, sizeof(entry->key), "%s", key);
    entry->value = value;
    snprintf(entry->tag, sizeof(entry->tag), "%s", tag);
    journal->count += 1;
    return true;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

JournalEntry jrn_pop_last(Journal *journal) {
    journal->count -= 1;
    return journal->entries[journal->count];
}

bool jrn_apply_undo(const JournalEntry *entry, Registry *registry) {
    if (entry->kind == JRN_REGISTER) {
        return reg_remove(registry, entry->dataset_id);
    }
    Dataset *dataset = reg_get(registry, entry->dataset_id);
    if (dataset == NULL) {
        return false;
    }
    if (entry->kind == JRN_APPEND) {
        Observation removed;
        dom_discard(dataset, entry->key, &removed);
        return true;
    }
    if (entry->kind == JRN_UPDATE) {
        Observation *observation = dom_get(dataset, entry->key);
        if (observation == NULL) {
            return false;
        }
        observation->value = entry->old_value;
        snprintf(observation->tag, sizeof(observation->tag), "%s", entry->old_tag);
        return true;
    }
    if (entry->kind == JRN_REMOVE) {
        Observation observation;
        dom_build_observation(&observation, entry->key, entry->value, entry->tag);
        return dom_put(dataset, &observation);
    }
    return false;
}
