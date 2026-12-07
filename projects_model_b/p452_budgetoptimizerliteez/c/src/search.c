#include "common.h"

typedef struct {
    bool has_cat;
    char category[CAT_CAP];
    bool has_status;
    BudgetState state;
    bool has_min;
    i64 minimum;
    bool has_max;
    i64 maximum;
    int sort_key;
    bool descending;
    bool has_top;
    i64 top;
} FilterOptions;

static bool parse_options(char **tokens, int count, FilterOptions *options,
                          StatusCode *status) {
    const char *allowed[] = {"cat", "status", "min_usage", "max_usage",
                             "sort", "order", "top"};
    ArgMap args;
    const char *value;
    *status = ST_BAD_ARG;
    memset(options, 0, sizeof(*options));
    options->sort_key = 0;
    if (!lex_parse_args(tokens, count, allowed, 7, &args)) {
        *status = ST_SYNTAX;
        return false;
    }
    value = arg_get(&args, "cat");
    if (value != NULL) {
        if (!lex_parse_category(value, options->category, CAT_CAP)) {
            return false;
        }
        options->has_cat = true;
    }
    value = arg_get(&args, "status");
    if (value != NULL && *value != '\0') {
        char upper[16];
        snprintf(upper, sizeof(upper), "%s", value);
        lex_upper(upper);
        if (!dom_parse_state(upper, &options->state)) {
            return false;
        }
        options->has_status = true;
    }
    value = arg_get(&args, "min_usage");
    if (value != NULL) {
        if (!lex_parse_i64(value, USAGE_MAX, &options->minimum)) {
            return false;
        }
        options->has_min = true;
    }
    value = arg_get(&args, "max_usage");
    if (value != NULL) {
        if (!lex_parse_i64(value, USAGE_MAX, &options->maximum)) {
            return false;
        }
        options->has_max = true;
    }
    value = arg_get(&args, "sort");
    if (value != NULL) {
        if (strcmp(value, "id") == 0) {
            options->sort_key = 0;
        } else if (strcmp(value, "usage") == 0) {
            options->sort_key = 1;
        } else if (strcmp(value, "limit") == 0) {
            options->sort_key = 2;
        } else if (strcmp(value, "spent") == 0) {
            options->sort_key = 3;
        } else {
            return false;
        }
    }
    value = arg_get(&args, "order");
    if (value != NULL) {
        if (strcmp(value, "asc") == 0) {
            options->descending = false;
        } else if (strcmp(value, "desc") == 0) {
            options->descending = true;
        } else {
            return false;
        }
    }
    value = arg_get(&args, "top");
    if (value != NULL) {
        if (!lex_parse_i64(value, 1000, &options->top) || options->top <= 0) {
            return false;
        }
        options->has_top = true;
    }
    if (options->has_min && options->has_max && options->minimum > options->maximum) {
        return false;
    }
    return true;
}

static i64 row_value(const Budget *budget, int sort_key) {
    if (sort_key == 1) {
        return dom_usage_bp(budget);
    }
    if (sort_key == 2) {
        return budget->limit;
    }
    return budget->spent;
}

static bool row_before(const Budget *left, const Budget *right, int sort_key,
                       bool descending) {
    int primary;
    if (sort_key == 0) {
        primary = strcmp(left->id, right->id);
        if (primary == 0) {
            return false;
        }
        return descending ? primary > 0 : primary < 0;
    }
    i64 a = row_value(left, sort_key);
    i64 b = row_value(right, sort_key);
    if (a != b) {
        return descending ? a > b : a < b;
    }
    return strcmp(left->id, right->id) < 0;
}

static void sort_rows(Budget **rows, size_t count, int sort_key, bool descending) {
    for (size_t index = 1; index < count; index++) {
        Budget *current = rows[index];
        size_t position = index;
        while (position > 0 &&
                row_before(current, rows[position - 1], sort_key, descending)) {
            rows[position] = rows[position - 1];
            position--;
        }
        rows[position] = current;
    }
}

void srch_filter(Registry *registry, char **tokens, int count) {
    FilterOptions options;
    StatusCode status = ST_BAD_ARG;
    size_t active_count = 0;
    size_t kept = 0;
    Budget **rows;
    if (!parse_options(tokens, count, &options, &status)) {
        print_error(status);
        return;
    }
    rows = reg_active(registry, &active_count);
    for (size_t index = 0; index < active_count; index++) {
        Budget *budget = rows[index];
        i64 bp = dom_usage_bp(budget);
        BudgetState state = dom_state_for(bp);
        if (options.has_cat && strcmp(budget->category, options.category) != 0) {
            continue;
        }
        if (options.has_status && state != options.state) {
            continue;
        }
        if (options.has_min && bp < options.minimum) {
            continue;
        }
        if (options.has_max && bp > options.maximum) {
            continue;
        }
        rows[kept] = budget;
        kept++;
    }
    sort_rows(rows, kept, options.sort_key, options.descending);
    size_t shown = kept;
    if (options.has_top && (size_t)options.top < shown) {
        shown = (size_t)options.top;
    }
    printf("OK FILTER count=%" PRId64 " shown=%" PRId64 "\n",
           (i64)kept, (i64)shown);
    for (size_t index = 0; index < shown; index++) {
        dom_print_row(rows[index]);
    }
    free(rows);
}
