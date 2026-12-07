#include "app.h"

typedef struct {
    int neg_score;
    int span;
    const char *scale_id;
    int score;
} RankRow;

static int scale_score(const Scale *scale) {
    int degrees = scale->degrees;
    int span = scale_span(scale);
    return (degrees * 1000) / (span + 1);
}

static int rank_row_cmp(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->neg_score != right->neg_score) {
        return left->neg_score - right->neg_score;
    }
    if (left->span != right->span) {
        return left->span - right->span;
    }
    return strcmp(left->scale_id, right->scale_id);
}

void rank_report(Store *store, int limit, int root_filter) {
    RankRow rows[STORE_CAPACITY];
    int row_count = 0;
    for (int index = 0; index < store->count; index += 1) {
        const Scale *scale = &store->items[index];
        if (root_filter >= 0 && scale->root != root_filter) {
            continue;
        }
        int score = scale_score(scale);
        rows[row_count].neg_score = -score;
        rows[row_count].span = scale_span(scale);
        rows[row_count].scale_id = scale->scale_id;
        rows[row_count].score = score;
        row_count += 1;
    }
    qsort(rows, (size_t)row_count, sizeof(RankRow), rank_row_cmp);
    int emit = row_count;
    if (emit > limit) {
        emit = limit;
    }
    printf("RANK %d", emit);
    for (int index = 0; index < emit; index += 1) {
        printf(" %s:%d", rows[index].scale_id, rows[index].score);
    }
    printf("\n");
}

void cmd_rank(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count < 2 || count > 3) {
        printf("ERR ARG\n");
        return;
    }
    long long limit = 0;
    if (!parse_int(tokens[1], &limit)) {
        printf("ERR ARG\n");
        return;
    }
    if (limit < 1 || limit > MAX_K) {
        printf("ERR ARG\n");
        return;
    }
    int root_filter = -1;
    if (count == 3) {
        long long value = 0;
        if (!parse_int(tokens[2], &value)) {
            printf("ERR ARG\n");
            return;
        }
        if (value < ROOT_MIN || value > ROOT_MAX) {
            printf("ERR ARG\n");
            return;
        }
        root_filter = (int)value;
    }
    rank_report(store, (int)limit, root_filter);
}
