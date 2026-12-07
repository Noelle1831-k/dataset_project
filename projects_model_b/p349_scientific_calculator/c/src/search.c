#include "common.h"

static int compare_ascending(const void *left_ptr, const void *right_ptr) {
    const Calculation *left = left_ptr;
    const Calculation *right = right_ptr;
    if (left->value < right->value) return -1;
    if (left->value > right->value) return 1;
    return strcmp(left->calc_id, right->calc_id);
}

static int compare_descending(const void *left_ptr, const void *right_ptr) {
    const Calculation *left = left_ptr;
    const Calculation *right = right_ptr;
    if (left->value > right->value) return -1;
    if (left->value < right->value) return 1;
    return strcmp(left->calc_id, right->calc_id);
}

StatusCode srch_parse_filters(char parts[MAX_PARTS][MAX_TOKEN], int start, int end,
                              FilterCriteria *out) {
    memset(out, 0, sizeof(*out));
    for (int index = start; index < end; ++index) {
        char *equal = strchr(parts[index], '=');
        if (equal == NULL) return ST_SYNTAX;
        *equal = '\0';
        const char *key = parts[index];
        const char *value = equal + 1;
        if (strcmp(key, "min") == 0) {
            if (out->has_min) return ST_BAD_ARG;
            if (lex_parse_int(value, &out->minimum) != ST_OK) return ST_BAD_ARG;
            out->has_min = true;
        } else if (strcmp(key, "max") == 0) {
            if (out->has_max) return ST_BAD_ARG;
            if (lex_parse_int(value, &out->maximum) != ST_OK) return ST_BAD_ARG;
            out->has_max = true;
        } else if (strcmp(key, "band") == 0) {
            if (out->has_band) return ST_BAD_ARG;
            snprintf(out->band, sizeof(out->band), "%s", value);
            out->has_band = true;
        } else {
            return ST_BAD_ARG;
        }
    }
    if (out->has_min && out->has_max && out->minimum > out->maximum) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

int srch_filter(Registry *reg, const FilterCriteria *criteria, Calculation *out, int max) {
    int used = 0;
    for (int index = 0; index < reg->calc_count && used < max; ++index) {
        Calculation *calc = &reg->calculations[index];
        if (criteria->has_min && calc->value < criteria->minimum) continue;
        if (criteria->has_max && calc->value > criteria->maximum) continue;
        if (criteria->has_band && strcmp(calc->band, criteria->band) != 0) continue;
        out[used++] = *calc;
    }
    qsort(out, (size_t)used, sizeof(Calculation), compare_ascending);
    return used;
}

int srch_leaderboard(Registry *reg, i64 limit, Calculation *out, int max, StatusCode *status) {
    if (limit <= 0) {
        *status = ST_RANGE;
        return 0;
    }
    int used = 0;
    for (int index = 0; index < reg->calc_count && used < max; ++index) {
        out[used++] = reg->calculations[index];
    }
    qsort(out, (size_t)used, sizeof(Calculation), compare_descending);
    if (limit < used) used = (int)limit;
    *status = ST_OK;
    return used;
}

void srch_format_ids(const Calculation *records, int count, char *out) {
    if (count == 0) {
        snprintf(out, MAX_OUT, "-");
        return;
    }
    size_t length = 0;
    out[0] = '\0';
    for (int index = 0; index < count; ++index) {
        const char *separator = index == 0 ? "" : ",";
        int written = snprintf(out + length, MAX_OUT - length, "%s%s",
                               separator, records[index].calc_id);
        if (written < 0) break;
        length += (size_t)written;
        if (length >= MAX_OUT) break;
    }
}

void srch_format_ranked(const Calculation *records, int count, char *out) {
    if (count == 0) {
        snprintf(out, MAX_OUT, "-");
        return;
    }
    size_t length = 0;
    out[0] = '\0';
    for (int index = 0; index < count; ++index) {
        const char *separator = index == 0 ? "" : ",";
        int written = snprintf(out + length, MAX_OUT - length, "%s%s:%" PRId64,
                               separator, records[index].calc_id, records[index].value);
        if (written < 0) break;
        length += (size_t)written;
        if (length >= MAX_OUT) break;
    }
}
