#include "common.h"

typedef struct {
    Dataset dataset;
    Stats stats;
} Row;

static bool allowed_keys(const Args *args, const char *const *allowed, int count) {
    for (int index = 0; index < args->count; index++) {
        bool known = false;
        for (int key = 0; key < count; key++) {
            if (strcmp(args->keys[index], allowed[key]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) return false;
    }
    return true;
}

static int compare_filter_rows(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->stats.max_score != b->stats.max_score) {
        return a->stats.max_score > b->stats.max_score ? -1 : 1;
    }
    return strcmp(a->dataset.id, b->dataset.id);
}

StatusCode srch_filter(Registry *registry, const Args *args, FILE *out) {
    static const char *const allowed[] = {"min_score", "max_score", "limit"};
    if (!allowed_keys(args, allowed, 3)) return ST_SYNTAX;
    const char *minimum_text = args_get(args, "min_score");
    if (minimum_text == NULL) return ST_BAD_ARG;
    const char *maximum_text = args_get(args, "max_score");
    const char *limit_text = args_get(args, "limit");
    int64_t minimum = 0;
    int64_t maximum = 10000;
    int64_t limit = 10;
    if (lex_decode_int(minimum_text, 0, 10000, &minimum) != ST_OK) return ST_BAD_ARG;
    if (maximum_text != NULL &&
        lex_decode_int(maximum_text, 0, 10000, &maximum) != ST_OK) return ST_BAD_ARG;
    if (limit_text != NULL && lex_decode_int(limit_text, 1, 64, &limit) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (minimum > maximum) return ST_BAD_ARG;
    Dataset datasets[MAX_DATASETS];
    int total = reg_collect(registry, datasets, MAX_DATASETS);
    Row rows[MAX_DATASETS];
    int matches = 0;
    for (int index = 0; index < total; index++) {
        Stats stats;
        met_compute(&datasets[index], &stats);
        if (minimum <= stats.max_score && stats.max_score <= maximum) {
            rows[matches].dataset = datasets[index];
            rows[matches].stats = stats;
            matches++;
        }
    }
    qsort(rows, (size_t)matches, sizeof(Row), compare_filter_rows);
    for (int index = 0; index < matches && index < (int)limit; index++) {
        met_print_filter_row(out, &rows[index].dataset, &rows[index].stats);
    }
    fprintf(out, "FILTER count=%d\n", matches);
    return ST_OK;
}

static bool row_precedes(const Row *left, const Row *right, const char *mode) {
    int left_value = met_metric_value(&left->stats, mode);
    int right_value = met_metric_value(&right->stats, mode);
    if (left_value != right_value) return left_value > right_value;
    return strcmp(left->dataset.id, right->dataset.id) < 0;
}

static void sort_rank_rows(Row *rows, int count, const char *mode) {
    for (int index = 0; index < count; index++) {
        for (int next = index + 1; next < count; next++) {
            if (row_precedes(&rows[next], &rows[index], mode)) {
                Row temporary = rows[index];
                rows[index] = rows[next];
                rows[next] = temporary;
            }
        }
    }
}

StatusCode srch_rank(Registry *registry, const Args *args, FILE *out) {
    static const char *const allowed[] = {"k", "by"};
    if (!allowed_keys(args, allowed, 2)) return ST_SYNTAX;
    const char *k_text = args_get(args, "k");
    const char *mode = args_get(args, "by");
    int64_t requested = 5;
    if (k_text != NULL && lex_decode_int(k_text, 1, 64, &requested) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (mode == NULL) mode = "max";
    if (strcmp(mode, "max") != 0 && strcmp(mode, "rate") != 0 &&
        strcmp(mode, "anomalies") != 0) {
        return ST_BAD_ARG;
    }
    Dataset datasets[MAX_DATASETS];
    int total = reg_collect(registry, datasets, MAX_DATASETS);
    Row rows[MAX_DATASETS];
    for (int index = 0; index < total; index++) {
        rows[index].dataset = datasets[index];
        met_compute(&datasets[index], &rows[index].stats);
    }
    sort_rank_rows(rows, total, mode);
    for (int index = 0; index < total && index < (int)requested; index++) {
        met_print_rank_row(out, index + 1, &rows[index].dataset, &rows[index].stats, mode);
    }
    fprintf(out, "RANK count=%d\n", total);
    return ST_OK;
}
