#include "app.h"

char *dup_string(const char *text) {
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, length + 1);
    return copy;
}

Quest *quest_create(const char *qid, long long enemy, long long skills, long long timeLimit) {
    Quest *quest = (Quest *)malloc(sizeof(Quest));
    if (quest == NULL) {
        return NULL;
    }
    quest->qid = dup_string(qid);
    if (quest->qid == NULL) {
        free(quest);
        return NULL;
    }
    quest->enemy = enemy;
    quest->skills = skills;
    quest->timeLimit = timeLimit;
    quest->revision = 0;
    quest->deleted = 0;
    return quest;
}

Snapshot quest_snapshot(const Quest *quest) {
    Snapshot snap;
    snap.enemy = quest->enemy;
    snap.skills = quest->skills;
    snap.timeLimit = quest->timeLimit;
    snap.revision = quest->revision;
    return snap;
}

void quest_restore(Quest *quest, const Snapshot *snap) {
    quest->enemy = snap->enemy;
    quest->skills = snap->skills;
    quest->timeLimit = snap->timeLimit;
    quest->revision = snap->revision;
    quest->deleted = 0;
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
    store->totalCreated = 0;
}

static void store_clear(Store *store) {
    size_t i = 0;
    while (i < store->count) {
        free(store->items[i]->qid);
        free(store->items[i]);
        i += 1;
    }
    store->count = 0;
    store->totalCreated = 0;
}

void store_reset(Store *store) {
    store_clear(store);
    free(store->items);
    store->items = NULL;
    store->capacity = 0;
}

static int store_reserve(Store *store) {
    if (store->count < store->capacity) {
        return 1;
    }
    size_t newCapacity = store->capacity == 0 ? 8 : store->capacity * 2;
    Quest **next = (Quest **)realloc(store->items, newCapacity * sizeof(Quest *));
    if (next == NULL) {
        return 0;
    }
    store->items = next;
    store->capacity = newCapacity;
    return 1;
}

int store_add(Store *store, Quest *quest) {
    if (!store_reserve(store)) {
        return 0;
    }
    store->items[store->count] = quest;
    store->count += 1;
    store->totalCreated += 1;
    return 1;
}

Quest *store_find(Store *store, const char *qid) {
    size_t i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i]->qid, qid) == 0) {
            return store->items[i];
        }
        i += 1;
    }
    return NULL;
}

Quest *store_find_active(Store *store, const char *qid) {
    Quest *quest = store_find(store, qid);
    if (quest == NULL || quest->deleted) {
        return NULL;
    }
    return quest;
}

int store_mark_deleted(Store *store, const char *qid, int flag) {
    Quest *quest = store_find(store, qid);
    if (quest == NULL) {
        return 0;
    }
    quest->deleted = flag;
    return 1;
}

int store_drop(Store *store, const char *qid) {
    size_t i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i]->qid, qid) == 0) {
            free(store->items[i]->qid);
            free(store->items[i]);
            size_t j = i;
            while (j + 1 < store->count) {
                store->items[j] = store->items[j + 1];
                j += 1;
            }
            store->count -= 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}

size_t store_size(const Store *store) {
    return store->count;
}
