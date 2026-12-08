#include "common.h"

static JournalBucket *bucket_find(Journal *journal, const char *id, int create) {
    for (size_t i = 0; i < journal->count; i += 1) {
        if (strcmp(journal->buckets[i].id, id) == 0) {
            return &journal->buckets[i];
        }
    }
    if (!create || journal->count >= MAX_HEROES) {
        return NULL;
    }
    JournalBucket *bucket = &journal->buckets[journal->count];
    memset(bucket, 0, sizeof(*bucket));
    snprintf(bucket->id, sizeof(bucket->id), "%s", id);
    journal->count += 1;
    return bucket;
}

int jrn_record(Journal *journal, const Hero *hero) {
    JournalBucket *bucket = bucket_find(journal, hero->id, 1);
    if (bucket == NULL) {
        return 0;
    }
    if (bucket->len >= MAX_HISTORY) {
        memmove(bucket->items, bucket->items + 1,
                (size_t)(MAX_HISTORY - 1) * sizeof(Hero));
        bucket->items[MAX_HISTORY - 1] = *hero;
        return 1;
    }
    if (bucket->len >= bucket->cap) {
        int next = bucket->cap == 0 ? 8 : bucket->cap * 2;
        if (next > MAX_HISTORY) {
            next = MAX_HISTORY;
        }
        Hero *grown = (Hero *)realloc(bucket->items, (size_t)next * sizeof(Hero));
        if (grown == NULL) {
            return 0;
        }
        bucket->items = grown;
        bucket->cap = next;
    }
    bucket->items[bucket->len] = *hero;
    bucket->len += 1;
    return 1;
}

StatusCode jrn_replay(Journal *journal, const char *id, int64_t steps, Hero *out) {
    JournalBucket *bucket = bucket_find(journal, id, 0);
    if (bucket == NULL) {
        return ST_NOT_FOUND;
    }
    if (steps <= 0 || steps > bucket->len) {
        return ST_EMPTY;
    }
    int index = bucket->len - (int)steps;
    *out = bucket->items[index];
    bucket->len = index;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->count; i += 1) {
        free(journal->buckets[i].items);
        journal->buckets[i].items = NULL;
        journal->buckets[i].len = 0;
        journal->buckets[i].cap = 0;
    }
    journal->count = 0;
}
