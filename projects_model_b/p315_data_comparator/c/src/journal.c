#include "common.h"

static JournalStack *jrn_find_stack(Journal *journal, const char *dataset_id) {
    for (int index = 0; index < journal->count; index += 1) {
        if (strcmp(journal->stacks[index].dataset_id, dataset_id) == 0) {
            return &journal->stacks[index];
        }
    }
    return NULL;
}

static JournalStack *jrn_get_stack(Journal *journal, const char *dataset_id) {
    JournalStack *found = jrn_find_stack(journal, dataset_id);
    if (found != NULL) {
        return found;
    }
    if (journal->count >= journal->capacity) {
        const int next_capacity = journal->capacity == 0 ? 4 : journal->capacity * 2;
        JournalStack *grown = (JournalStack *)realloc(
            journal->stacks, (size_t)next_capacity * sizeof(JournalStack));
        if (grown == NULL) {
            return NULL;
        }
        journal->stacks = grown;
        journal->capacity = next_capacity;
    }
    found = &journal->stacks[journal->count];
    memset(found, 0, sizeof(*found));
    strncpy(found->dataset_id, dataset_id, DOM_MAX_ID);
    found->dataset_id[DOM_MAX_ID] = '\0';
    journal->count += 1;
    return found;
}

StatusCode jrn_record(Journal *journal, const char *dataset_id, const char *row_id,
                      int existed, const int64_t *old_vals, int ncols) {
    JournalStack *stack = jrn_get_stack(journal, dataset_id);
    if (stack == NULL) {
        return ST_BAD_ARG;
    }
    if (stack->count >= stack->capacity) {
        const int next_capacity = stack->capacity == 0 ? 8 : stack->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(
            stack->items, (size_t)next_capacity * sizeof(JournalEntry));
        if (grown == NULL) {
            return ST_BAD_ARG;
        }
        stack->items = grown;
        stack->capacity = next_capacity;
    }
    JournalEntry *entry = &stack->items[stack->count];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->row_id, row_id, DOM_MAX_ID);
    entry->row_id[DOM_MAX_ID] = '\0';
    entry->existed = existed;
    entry->ncols = ncols;
    if (existed && old_vals != NULL) {
        for (int col = 0; col < ncols; col += 1) {
            entry->old_vals[col] = old_vals[col];
        }
    }
    stack->count += 1;
    journal->records += 1;
    return ST_OK;
}

int jrn_count(Journal *journal, const char *dataset_id) {
    JournalStack *stack = jrn_find_stack(journal, dataset_id);
    return stack == NULL ? 0 : stack->count;
}

int jrn_undo(Journal *journal, DomDataset *dataset, int steps) {
    JournalStack *stack = jrn_find_stack(journal, dataset->id);
    if (stack == NULL) {
        return 0;
    }
    int applied = 0;
    while (applied < steps && stack->count > 0) {
        JournalEntry *entry = &stack->items[stack->count - 1];
        if (entry->existed) {
            (void)dom_put(dataset, entry->row_id, entry->old_vals);
        } else {
            (void)dom_erase(dataset, entry->row_id);
        }
        stack->count -= 1;
        journal->records -= 1;
        applied += 1;
    }
    return applied;
}

int jrn_describe(Journal *journal, const char *dataset_id, char *buffer, size_t capacity) {
    return snprintf(buffer, capacity, "journal=%s entries=%d",
                    dataset_id, jrn_count(journal, dataset_id));
}
