#include "app.h"

typedef struct {
    Record *records;
    size_t count;
    size_t capacity;
} History;

static History hist = {NULL, 0, 0};

static void history_clear(void) {
    size_t i = 0;
    while (i < hist.count) {
        free(hist.records[i].qid);
        i += 1;
    }
    hist.count = 0;
}

void history_reset(void) {
    history_clear();
    free(hist.records);
    hist.records = NULL;
    hist.capacity = 0;
}

static int history_reserve(void) {
    if (hist.count < hist.capacity) {
        return 1;
    }
    size_t newCapacity = hist.capacity == 0 ? 8 : hist.capacity * 2;
    Record *next = (Record *)realloc(hist.records, newCapacity * sizeof(Record));
    if (next == NULL) {
        return 0;
    }
    hist.records = next;
    hist.capacity = newCapacity;
    return 1;
}

static void history_push(int op, const char *qid, const Snapshot *snap) {
    if (!history_reserve()) {
        return;
    }
    Record *record = &hist.records[hist.count];
    record->qid = dup_string(qid);
    if (record->qid == NULL) {
        return;
    }
    record->op = op;
    if (snap != NULL) {
        record->snap = *snap;
    }
    hist.count += 1;
}

void record_add(const char *qid) {
    history_push(1, qid, NULL);
}

void record_update(const char *qid, const Snapshot *snap) {
    history_push(2, qid, snap);
}

void record_delete(const char *qid) {
    history_push(3, qid, NULL);
}

int history_depth(void) {
    return (int)hist.count;
}

static int apply_inverse(Store *store, const Record *record) {
    if (record->op == 1) {
        return store_drop(store, record->qid);
    }
    if (record->op == 2) {
        Quest *quest = store_find(store, record->qid);
        if (quest == NULL) {
            return 0;
        }
        quest_restore(quest, &record->snap);
        return 1;
    }
    if (record->op == 3) {
        return store_mark_deleted(store, record->qid, 0);
    }
    return 0;
}

int undo_apply(Store *store, long long count) {
    int applied = 0;
    long long remaining = count;
    while (remaining > 0) {
        if (hist.count == 0) {
            break;
        }
        Record record = hist.records[hist.count - 1];
        hist.count -= 1;
        if (apply_inverse(store, &record)) {
            applied += 1;
        }
        free(record.qid);
        remaining -= 1;
    }
    return applied;
}

void cmd_undo(Store *store, char tokens[][MAX_TOKEN], int ntok) {
    int argc = ntok - 1;
    if (argc > 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    long long count = 1;
    if (argc == 1) {
        long long parsed = 0;
        if (!parse_uint(tokens[1], &parsed)) {
            printf("ERR BAD_ARGS\n");
            return;
        }
        if (parsed > MAX_UNDO) {
            printf("ERR RANGE\n");
            return;
        }
        count = parsed;
    }
    int applied = undo_apply(store, count);
    printf("UNDO %d\n", applied);
}
