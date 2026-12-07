#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->capacity = 100;
}

void store_reset(Store *store, int capacity) {
    store->count = 0;
    store->capacity = capacity;
}

Quest *store_get(Store *store, const char *qid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->quests[i].qid, qid) == 0) {
            return &store->quests[i];
        }
        i += 1;
    }
    return NULL;
}

int store_add(Store *store, const Quest *quest) {
    int existing = store_get(store, quest->qid) != NULL;
    if (!existing && store->count >= store->capacity) {
        return 0;
    }
    if (existing) {
        Quest *slot = store_get(store, quest->qid);
        *slot = *quest;
        return 1;
    }
    if (store->count >= MAX_QUESTS) {
        return 0;
    }
    store->quests[store->count] = *quest;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *qid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->quests[i].qid, qid) == 0) {
            int move = i;
            while (move + 1 < store->count) {
                store->quests[move] = store->quests[move + 1];
                move += 1;
            }
            store->count -= 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}
