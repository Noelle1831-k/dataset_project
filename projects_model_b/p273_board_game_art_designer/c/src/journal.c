#include "common.h"

bool jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    return true;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->count; ++i) free(journal->buckets[i].snaps);
    free(journal->buckets);
    journal->buckets = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static JournalBucket *find_bucket(Journal *journal, const char *id) {
    for (size_t i = 0; i < journal->count; ++i) {
        if (strcmp(journal->buckets[i].id, id) == 0) return &journal->buckets[i];
    }
    return NULL;
}

static JournalBucket *make_bucket(Journal *journal, const char *id) {
    JournalBucket *existing = find_bucket(journal, id);
    if (existing != NULL) return existing;
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        JournalBucket *buckets = (JournalBucket *)realloc(journal->buckets, next * sizeof(JournalBucket));
        if (buckets == NULL) return NULL;
        journal->buckets = buckets;
        journal->capacity = next;
    }
    JournalBucket *bucket = &journal->buckets[journal->count];
    memset(bucket, 0, sizeof(*bucket));
    strncpy(bucket->id, id, sizeof(bucket->id) - 1);
    journal->count += 1;
    return bucket;
}

bool jrn_record(Journal *journal, const char *id, bool existed, const Asset *prior) {
    JournalBucket *bucket = make_bucket(journal, id);
    if (bucket == NULL) return false;
    if (bucket->count == bucket->capacity) {
        size_t next = bucket->capacity == 0 ? 4 : bucket->capacity * 2;
        JournalSnap *snaps = (JournalSnap *)realloc(bucket->snaps, next * sizeof(JournalSnap));
        if (snaps == NULL) return false;
        bucket->snaps = snaps;
        bucket->capacity = next;
    }
    JournalSnap *snap = &bucket->snaps[bucket->count];
    snap->existed = existed;
    if (prior != NULL) snap->prior = *prior;
    bucket->count += 1;
    return true;
}

size_t jrn_depth(const Journal *journal, const char *id) {
    for (size_t i = 0; i < journal->count; ++i) {
        if (strcmp(journal->buckets[i].id, id) == 0) return journal->buckets[i].count;
    }
    return 0;
}

bool jrn_rollback(Journal *journal, const char *id, int64_t steps, Registry *registry) {
    JournalBucket *bucket = find_bucket(journal, id);
    if (bucket == NULL || steps < 1 || bucket->count < (size_t)steps) return false;
    for (int64_t i = 0; i < steps; ++i) {
        JournalSnap *snap = &bucket->snaps[bucket->count - 1];
        if (snap->existed) reg_put(registry, &snap->prior);
        else reg_remove(registry, id);
        bucket->count -= 1;
    }
    return true;
}
