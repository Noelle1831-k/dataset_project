#include "app.h"

void store_init(Store *store) {
    store->conditions = NULL;
    store->size = 0;
    store->capacity = 0;
    store->cases = NULL;
    store->case_size = 0;
    store->case_capacity = 0;
    store->case_counter = 0;
}

void store_free(Store *store) {
    free(store->conditions);
    free(store->cases);
    store->conditions = NULL;
    store->cases = NULL;
    store->size = 0;
    store->case_size = 0;
}

void condition_clear(Condition *condition) {
    memset(condition, 0, sizeof(*condition));
}

void case_clear(CaseRecord *item) {
    memset(item, 0, sizeof(*item));
}

int store_find(const Store *store, const char *cond_id) {
    size_t index = 0;
    for (index = 0; index < store->size; index += 1) {
        if (strcmp(store->conditions[index].cond_id, cond_id) == 0) {
            return (int)index;
        }
    }
    return -1;
}

Condition *store_get(const Store *store, const char *cond_id) {
    int index = store_find(store, cond_id);
    if (index < 0) {
        return NULL;
    }
    return &store->conditions[(size_t)index];
}

int store_put(Store *store, const Condition *condition) {
    int index = store_find(store, condition->cond_id);
    if (index >= 0) {
        store->conditions[(size_t)index] = *condition;
        return 1;
    }
    if (store->size == store->capacity) {
        size_t next = store->capacity == 0 ? 8 : store->capacity * 2;
        Condition *grown = realloc(store->conditions, next * sizeof(Condition));
        if (grown == NULL) {
            return 0;
        }
        store->conditions = grown;
        store->capacity = next;
    }
    store->conditions[store->size] = *condition;
    store->size += 1;
    return 1;
}

int store_delete(Store *store, const char *cond_id) {
    int index = store_find(store, cond_id);
    size_t move = 0;
    if (index < 0) {
        return 0;
    }
    for (move = (size_t)index; move + 1 < store->size; move += 1) {
        store->conditions[move] = store->conditions[move + 1];
    }
    store->size -= 1;
    return 1;
}

void store_next_case_id(Store *store, char *out) {
    store->case_counter += 1;
    snprintf(out, MAX_WORD, "C%04d", store->case_counter);
}

int store_add_case(Store *store, const CaseRecord *item) {
    if (store->case_size == store->case_capacity) {
        size_t next = store->case_capacity == 0 ? 8 : store->case_capacity * 2;
        CaseRecord *grown = realloc(store->cases, next * sizeof(CaseRecord));
        if (grown == NULL) {
            return 0;
        }
        store->cases = grown;
        store->case_capacity = next;
    }
    store->cases[store->case_size] = *item;
    store->case_size += 1;
    return 1;
}

int store_remove_case(Store *store, const char *case_id) {
    size_t index = 0;
    size_t move = 0;
    for (index = 0; index < store->case_size; index += 1) {
        if (strcmp(store->cases[index].case_id, case_id) == 0) {
            for (move = index; move + 1 < store->case_size; move += 1) {
                store->cases[move] = store->cases[move + 1];
            }
            store->case_size -= 1;
            return 1;
        }
    }
    return 0;
}
