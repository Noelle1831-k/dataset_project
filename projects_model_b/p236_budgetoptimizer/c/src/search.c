#include "common.h"

static const char *const FILTER_KEYS[] = {"cat", "min", "max", "status", "sort", "top"};
static const char *const LEADERBOARD_KEYS[] = {"top", "metric"};
static const char *const SORT_KEYS[] = {"name", "spent", "budget", "util", "overspend"};
static const char *const STATUS_KEYS[] = {"under", "exact", "over"};
static const char *const METRIC_KEYS[] = {"spent", "overspend", "util"};

int64_t srch_metric_value(const Category *category, const char *metric) {
    if (strcmp(metric, "spent") == 0) {
        return category->spent;
    }
    if (strcmp(metric, "util") == 0) {
        return dom_util_bp(category->spent, category->budget);
    }
    return dom_overspend_of(category->spent, category->budget);
}

static int compare_items(const Category *left, const Category *right, const char *key) {
    if (strcmp(key, "name") == 0) {
        return strcmp(left->name, right->name);
    }
    int64_t left_value = srch_metric_value(left, key);
    int64_t right_value = srch_metric_value(right, key);
    if (left_value != right_value) {
        return left_value > right_value ? -1 : 1;
    }
    return strcmp(left->name, right->name);
}

void srch_sort(Category **items, int count, const char *key) {
    for (int index = 1; index < count; ++index) {
        Category *moving = items[index];
        int position = index - 1;
        while (position >= 0 && compare_items(items[position], moving, key) > 0) {
            items[position + 1] = items[position];
            position -= 1;
        }
        items[position + 1] = moving;
    }
}

int srch_select(Registry *repo, const Options *opts, Category **picked, int cap,
                LexCode *err) {
    bool has_min = lex_has_option(opts, "min");
    bool has_max = lex_has_option(opts, "max");
    bool has_cat = lex_has_option(opts, "cat");
    bool has_status = lex_has_option(opts, "status");
    int64_t minimum = 0;
    int64_t maximum = 0;
    char wanted[P236_MAX_NAME];
    char status[16];
    if (has_min) {
        LexCode code = lex_parse_int(lex_option_value(opts, "min"), 0, P236_SCAN_LIMIT, &minimum);
        if (code != LEX_OK) {
            *err = code;
            return -1;
        }
    }
    if (has_max) {
        LexCode code = lex_parse_int(lex_option_value(opts, "max"), 0, P236_SCAN_LIMIT, &maximum);
        if (code != LEX_OK) {
            *err = code;
            return -1;
        }
    }
    if (has_cat) {
        if (lex_parse_name(lex_option_value(opts, "cat"), wanted) != LEX_OK) {
            *err = LEX_SYNTAX;
            return -1;
        }
    }
    if (has_status) {
        if (lex_parse_keyword(lex_option_value(opts, "status"), STATUS_KEYS, 3, status,
                              sizeof(status)) != LEX_OK) {
            *err = LEX_ARG;
            return -1;
        }
    }
    if (has_min && has_max && minimum > maximum) {
        *err = LEX_RANGE;
        return -1;
    }
    int count = 0;
    for (size_t index = 0; index < repo->len; ++index) {
        Category *item = &repo->items[index];
        if (has_cat && strcmp(item->name, wanted) != 0) {
            continue;
        }
        if (has_min && item->spent < minimum) {
            continue;
        }
        if (has_max && item->spent > maximum) {
            continue;
        }
        if (has_status && strcmp(dom_status_of(item->spent, item->budget), status) != 0) {
            continue;
        }
        if (count >= cap) {
            *err = LEX_RANGE;
            return -1;
        }
        picked[count] = item;
        count += 1;
    }
    return count;
}

int srch_filter(Registry *repo, char args[][P236_MAX_TOKEN], int nargs,
                char out[][P236_MAX_LINE], int cap, LexCode *err) {
    Options opts;
    LexCode code = lex_split_options(args, nargs, FILTER_KEYS, 6, &opts);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    char key[32] = "name";
    if (lex_has_option(&opts, "sort")) {
        code = lex_parse_keyword(lex_option_value(&opts, "sort"), SORT_KEYS, 5, key, sizeof(key));
        if (code != LEX_OK) {
            *err = code;
            return -1;
        }
    }
    bool has_top = lex_has_option(&opts, "top");
    int64_t top = 0;
    if (has_top) {
        code = lex_parse_int(lex_option_value(&opts, "top"), 1, P236_MAX_TOP, &top);
        if (code != LEX_OK) {
            *err = code;
            return -1;
        }
    }
    Category *picked[P236_MAX_RESULTS];
    int count = srch_select(repo, &opts, picked, P236_MAX_RESULTS, err);
    if (count < 0) {
        return -1;
    }
    srch_sort(picked, count, key);
    if (has_top && top < (int64_t)count) {
        count = (int)top;
    }
    if (count + 1 > cap) {
        *err = LEX_RANGE;
        return -1;
    }
    snprintf(out[0], P236_MAX_LINE, "RESULT count=%d", count);
    for (int index = 0; index < count; ++index) {
        met_format_row(picked[index], out[index + 1], P236_MAX_LINE);
    }
    return count + 1;
}

int srch_leaderboard(Registry *repo, char args[][P236_MAX_TOKEN], int nargs,
                     char out[][P236_MAX_LINE], int cap, LexCode *err) {
    Options opts;
    LexCode code = lex_split_options(args, nargs, LEADERBOARD_KEYS, 2, &opts);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    char metric[32] = "overspend";
    if (lex_has_option(&opts, "metric")) {
        code = lex_parse_keyword(lex_option_value(&opts, "metric"), METRIC_KEYS, 3, metric,
                                 sizeof(metric));
        if (code != LEX_OK) {
            *err = code;
            return -1;
        }
    }
    int64_t top = P236_DEFAULT_TOP;
    if (lex_has_option(&opts, "top")) {
        code = lex_parse_int(lex_option_value(&opts, "top"), 1, P236_MAX_TOP, &top);
        if (code != LEX_OK) {
            *err = code;
            return -1;
        }
    }
    if (repo->len > P236_MAX_RESULTS) {
        *err = LEX_RANGE;
        return -1;
    }
    Category *picked[P236_MAX_RESULTS];
    int count = 0;
    for (size_t index = 0; index < repo->len; ++index) {
        picked[count] = &repo->items[index];
        count += 1;
    }
    srch_sort(picked, count, metric);
    if (top < (int64_t)count) {
        count = (int)top;
    }
    if (count + 1 > cap) {
        *err = LEX_RANGE;
        return -1;
    }
    snprintf(out[0], P236_MAX_LINE, "RESULT count=%d", count);
    for (int index = 0; index < count; ++index) {
        met_rank_line(index + 1, picked[index], srch_metric_value(picked[index], metric),
                      out[index + 1], P236_MAX_LINE);
    }
    return count + 1;
}
