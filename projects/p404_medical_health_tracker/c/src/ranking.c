#include "app.h"

static int rank_metric = 0;

static long long metric_value(const Record *record, int metric) {
    if (metric == 0) {
        return record->steps;
    }
    if (metric == 1) {
        return record->sleep;
    }
    if (metric == 2) {
        return record->calories;
    }
    if (metric == 3) {
        return record->stress;
    }
    return record_score(record);
}

static int compare_rank(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    long long a_value = metric_value(a, rank_metric);
    long long b_value = metric_value(b, rank_metric);
    if (a_value != b_value) {
        return a_value > b_value ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

static int metric_index(const char *metric) {
    if (strcmp(metric, "steps") == 0) {
        return 0;
    }
    if (strcmp(metric, "sleep") == 0) {
        return 1;
    }
    if (strcmp(metric, "calories") == 0) {
        return 2;
    }
    if (strcmp(metric, "stress") == 0) {
        return 3;
    }
    if (strcmp(metric, "score") == 0) {
        return 4;
    }
    return -1;
}

void cmd_rank(State *state, char **args, int argc) {
    long long limit = 0;
    int metric = -1;
    int count = 0;
    int chosen = 0;
    int index = 0;
    Record rows[MAX_RECORDS];
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_integer(args[0], &limit) ||
        limit < 1LL || limit > 1000000000LL) {
        printf("ERR ARG\n");
        return;
    }
    metric = metric_index(args[1]);
    if (metric < 0) {
        printf("ERR ARG\n");
        return;
    }
    count = state_snapshot(state, rows);
    rank_metric = metric;
    qsort(rows, (size_t)count, sizeof(Record), compare_rank);
    chosen = count;
    if (limit < (long long)chosen) {
        chosen = (int)limit;
    }
    printf("RANK %d\n", chosen);
    for (index = 0; index < chosen; ++index) {
        printf("TOP %d %lld %lld\n", index + 1, rows[index].id,
               metric_value(&rows[index], metric));
    }
}
