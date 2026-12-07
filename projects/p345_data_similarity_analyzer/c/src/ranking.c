#include "app.h"

typedef struct {
    int score;
    char ds_id[ID_LEN + 1];
} RankRow;

static void sort_rows(RankRow *rows, int count) {
    for (int index = 1; index < count; index += 1) {
        RankRow key = rows[index];
        int slot = index - 1;
        while (slot >= 0 && (rows[slot].score < key.score ||
                             (rows[slot].score == key.score &&
                              strcmp(rows[slot].ds_id, key.ds_id) > 0))) {
            rows[slot + 1] = rows[slot];
            slot -= 1;
        }
        rows[slot + 1] = key;
    }
}

void cmd_near(Store *store, char (*args)[WORD_LEN + 1], int argc) {
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *ds_id = args[0];
    if (!is_valid_id(ds_id)) {
        printf("ERR ARG\n");
        return;
    }
    long long limit = 0;
    if (!parse_uint(args[1], &limit) || limit < 1 || limit > MAX_K) {
        printf("ERR ARG\n");
        return;
    }
    const char *metric = parse_metric(args[2]);
    if (metric == NULL) {
        printf("ERR ARG\n");
        return;
    }
    Dataset *source = store_get(store, ds_id);
    if (source == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    Dataset *sorted[MAX_DATASETS];
    int count = store_collect_sorted(store, sorted);
    RankRow rows[MAX_DATASETS];
    int row_count = 0;
    for (int index = 0; index < count; index += 1) {
        if (strcmp(sorted[index]->ds_id, ds_id) == 0) {
            continue;
        }
        rows[row_count].score = sim_score(source, sorted[index], metric);
        strcpy(rows[row_count].ds_id, sorted[index]->ds_id);
        row_count += 1;
    }
    sort_rows(rows, row_count);
    int shown = (int)limit;
    if (shown > row_count) {
        shown = row_count;
    }
    printf("NEAR %d\n", shown);
    for (int index = 0; index < shown; index += 1) {
        printf("RANK %d %s %d\n", index + 1, rows[index].ds_id, rows[index].score);
    }
}
