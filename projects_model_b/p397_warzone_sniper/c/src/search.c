#include "common.h"

static const char *const FILTER_KEYS[] = {"status", "min_threat", "max_distance",
                                          "sort", "order", "limit"};

static void srch_fail(char *err, size_t cap, const char *code) {
    snprintf(err, cap, "%s", code);
}

static void srch_upper(char *dest, size_t cap, const char *source) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        dest[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    dest[index] = '\0';
}

static int srch_compare_numbers(int64_t left, int64_t right, bool descending,
                                const char *left_id, const char *right_id) {
    if (left != right) {
        const int base = left < right ? -1 : 1;
        return descending ? -base : base;
    }
    return strcmp(left_id, right_id) < 0 ? -1 : 1;
}

static int srch_compare(const Target *left, const Target *right,
                        const char *sort_name, bool descending) {
    if (strcmp(sort_name, "DISTANCE") == 0) {
        return srch_compare_numbers(left->distance, right->distance, descending,
                                    left->ident, right->ident);
    }
    if (strcmp(sort_name, "THREAT") == 0) {
        return srch_compare_numbers(left->threat, right->threat, descending,
                                    left->ident, right->ident);
    }
    if (strcmp(sort_name, "PRIORITY") == 0) {
        return srch_compare_numbers(left->priority, right->priority, descending,
                                    left->ident, right->ident);
    }
    if (strcmp(sort_name, "SCORE") == 0) {
        return srch_compare_numbers(left->best, right->best, descending,
                                    left->ident, right->ident);
    }
    const int base = strcmp(left->ident, right->ident) < 0 ? -1 : 1;
    return descending ? -base : base;
}

static void srch_sort(const Target **selected, int count, const char *sort_name,
                      bool descending) {
    for (int index = 1; index < count; ++index) {
        const Target *key = selected[index];
        int slot = index;
        while (slot > 0 &&
               srch_compare(selected[slot - 1], key, sort_name, descending) > 0) {
            selected[slot] = selected[slot - 1];
            --slot;
        }
        selected[slot] = key;
    }
}

StatusCode srch_execute(const Registry *registry, const LexLine *line,
                        Response *response, char *err, size_t err_cap) {
    if (lex_ensure_keys(line, FILTER_KEYS, 6, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *status_text = NULL;
    const char *sort_text = NULL;
    const char *order_text = NULL;
    if (lex_optional_text(line, "status", "ANY", 15, &status_text, err, err_cap) != ST_OK ||
        lex_optional_text(line, "sort", "ID", 10, &sort_text, err, err_cap) != ST_OK ||
        lex_optional_text(line, "order", "ASC", 10, &order_text, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    char status[16];
    char sort_name[16];
    char order[16];
    srch_upper(status, sizeof(status), status_text);
    srch_upper(sort_name, sizeof(sort_name), sort_text);
    srch_upper(order, sizeof(order), order_text);
    if (strcmp(status, "ANY") != 0 && strcmp(status, "ACTIVE") != 0 &&
        strcmp(status, "ELIMINATED") != 0) {
        srch_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    if (strcmp(sort_name, "ID") != 0 && strcmp(sort_name, "DISTANCE") != 0 &&
        strcmp(sort_name, "THREAT") != 0 && strcmp(sort_name, "PRIORITY") != 0 &&
        strcmp(sort_name, "SCORE") != 0) {
        srch_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    if (strcmp(order, "ASC") != 0 && strcmp(order, "DESC") != 0) {
        srch_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    int64_t min_threat = 0;
    int64_t max_distance = 0;
    int64_t limit = 0;
    if (lex_optional_int(line, "min_threat", 0, 100, 0, &min_threat, err, err_cap) != ST_OK ||
        lex_optional_int(line, "max_distance", 0, 9999, 9999, &max_distance, err, err_cap) != ST_OK ||
        lex_optional_int(line, "limit", 1, 128, 128, &limit, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    const Target *selected[MAX_TARGETS];
    int matched = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Target *target = &registry->items[index];
        if (strcmp(status, "ACTIVE") == 0 && target->state != TS_ACTIVE) {
            continue;
        }
        if (strcmp(status, "ELIMINATED") == 0 && target->state != TS_ELIMINATED) {
            continue;
        }
        if (target->threat < min_threat || target->distance > max_distance) {
            continue;
        }
        selected[matched] = target;
        ++matched;
    }
    srch_sort(selected, matched, sort_name, strcmp(order, "DESC") == 0);
    int shown = matched;
    if ((int64_t)shown > limit) {
        shown = (int)limit;
    }
    char row[RES_LINE_MAX];
    for (int index = 0; index < shown; ++index) {
        met_render_row(row, sizeof(row), "ROW", selected[index]);
        out_add_line(response, row);
    }
    char summary[RES_LINE_MAX];
    snprintf(summary, sizeof(summary), "FILTER matched=%d shown=%d", matched, shown);
    out_add_line(response, summary);
    return ST_OK;
}
