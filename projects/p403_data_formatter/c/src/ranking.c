#include "app.h"

static int compare_score(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->score != b->score) {
        return a->score < b->score ? 1 : -1;
    }
    int by_name = strcmp(a->name, b->name);
    if (by_name != 0) {
        return by_name;
    }
    return (a->id > b->id) - (a->id < b->id);
}

static int compare_name(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    int by_name = strcmp(a->name, b->name);
    if (by_name != 0) {
        return by_name;
    }
    if (a->score != b->score) {
        return a->score < b->score ? 1 : -1;
    }
    return (a->id > b->id) - (a->id < b->id);
}

void rank_records(const Store *store, char args[][TOKEN_MAX], int argc, FILE *out) {
    if (argc != 2) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    if (strcmp(args[0], "score") != 0 && strcmp(args[0], "name") != 0) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    long long parsed = 0;
    if (!parse_integer(args[1], &parsed) || parsed < 1 || parsed > 10000) {
        fprintf(out, "ERR VALUE\n");
        return;
    }
    RecordVec records;
    store_collect(store, &records);
    if (strcmp(args[0], "score") == 0) {
        qsort(records.items, records.len, sizeof(Record), compare_score);
    } else {
        qsort(records.items, records.len, sizeof(Record), compare_name);
    }
    size_t limit = (size_t)parsed < records.len ? (size_t)parsed : records.len;
    size_t index = 0;
    while (index < limit) {
        const Record *record = &records.items[index];
        fprintf(out, "RANK %d %d %s %d\n", (int)(index + 1), record->id,
                record->name, record->score);
        index += 1;
    }
    fprintf(out, "COUNT %d\n", (int)limit);
    free(records.items);
}
