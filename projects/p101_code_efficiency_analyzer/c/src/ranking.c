#include "app.h"

int64_t work_per_element(const Record *record)
{
    return (record->ops * 1000LL) / record->n;
}

int64_t space_per_element(const Record *record)
{
    return (record->space * 1000LL) / record->n;
}

int64_t time_points(const Record *record)
{
    int64_t work = work_per_element(record);
    if (work > FULL_POINTS) {
        return 0;
    }
    return FULL_POINTS - work;
}

int64_t space_points(const Record *record)
{
    int64_t work = space_per_element(record);
    if (work > FULL_POINTS) {
        return 0;
    }
    return FULL_POINTS - work;
}

int64_t score_of(const Record *record)
{
    return (time_points(record) * 6 + space_points(record) * 4) / 10;
}

const char *grade_of(const Record *record)
{
    int64_t score = score_of(record);
    if (score >= 8500) {
        return "A";
    }
    if (score >= 7000) {
        return "B";
    }
    if (score >= 5000) {
        return "C";
    }
    if (score >= 2500) {
        return "D";
    }
    return "E";
}

const char *band_of(const Record *record)
{
    int64_t n = record->n;
    int64_t ops = record->ops;
    if (ops <= n + 8) {
        return "CONST";
    }
    if (ops <= 4 * n + 16) {
        return "LINEAR";
    }
    if (ops <= 64 * n + 64) {
        return "NLOGN";
    }
    if (ops <= n * n) {
        return "QUADRATIC";
    }
    return "EXPONENTIAL";
}

int64_t metric_value(const Record *record, const char *field)
{
    if (strcmp(field, "score") == 0) {
        return score_of(record);
    }
    if (strcmp(field, "n") == 0) {
        return record->n;
    }
    if (strcmp(field, "ops") == 0) {
        return record->ops;
    }
    return record->space;
}

static const char *sort_field = "score";

static int compare_records(const void *left_ptr, const void *right_ptr)
{
    const Record *left = (const Record *)left_ptr;
    const Record *right = (const Record *)right_ptr;
    int64_t left_value = metric_value(left, sort_field);
    int64_t right_value = metric_value(right, sort_field);
    if (left_value != right_value) {
        return left_value > right_value ? -1 : 1;
    }
    if (left->ops != right->ops) {
        return left->ops < right->ops ? -1 : 1;
    }
    return strcmp(left->rid, right->rid);
}

void cmd_rank(Store *store, const Tokens *tokens)
{
    if (tokens->count < 2 || tokens->count > 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int64_t k = 0;
    if (!parse_int(tokens->tokens[1], &k) || k <= 0) {
        printf("ERR RANGE\n");
        return;
    }
    const char *field = "score";
    if (tokens->count == 3) {
        field = tokens->tokens[2];
        if (strcmp(field, "score") != 0 && field_of(field) == NULL) {
            printf("ERR ARG\n");
            return;
        }
    }
    int total = store_count(store);
    if (total == 0) {
        printf("RANK 0\n");
        return;
    }
    Record *items = (Record *)malloc(sizeof(Record) * (size_t)total);
    if (items == NULL) {
        printf("ERR STATE\n");
        return;
    }
    for (int i = 0; i < total; i += 1) {
        items[i] = store->items[i];
    }
    sort_field = field;
    qsort(items, (size_t)total, sizeof(Record), compare_records);
    int64_t take = k;
    if (take > (int64_t)total) {
        take = (int64_t)total;
    }
    printf("RANK %lld\n", (long long)take);
    for (int64_t pos = 0; pos < take; pos += 1) {
        const Record *record = &items[pos];
        printf("R %lld %s %lld %lld %s\n", (long long)(pos + 1), record->rid,
               (long long)metric_value(record, field), (long long)score_of(record),
               grade_of(record));
    }
    free(items);
}
