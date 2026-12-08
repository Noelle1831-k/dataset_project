#include "common.h"

const char *const FILTER_KEYS[] = {
    "type", "min_stops", "max_stops", "min_angle", "max_angle", "sort", "limit", "mode",
};
const int FILTER_KEYS_COUNT = 8;

StatusCode srch_parse(const FieldMap *fields, Query *query) {
    query->type[0] = '\0';
    query->min_stops = 0;
    query->max_stops = 16;
    query->min_angle = 0;
    query->max_angle = 359;
    snprintf(query->sort, sizeof(query->sort), "%s", "id");
    query->limit = 0;
    snprintf(query->mode, sizeof(query->mode), "%s", "list");
    StatusCode status = ST_OK;
    if (lex_has(fields, "type")) {
        status = lex_type(fields, query->type, sizeof(query->type));
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(fields, "min_stops")) {
        i64 value = 0;
        status = lex_int(fields, "min_stops", 0, 16, &value);
        if (status != ST_OK) {
            return status;
        }
        query->min_stops = value;
    }
    if (lex_has(fields, "max_stops")) {
        i64 value = 0;
        status = lex_int(fields, "max_stops", 0, 16, &value);
        if (status != ST_OK) {
            return status;
        }
        query->max_stops = value;
    }
    if (lex_has(fields, "min_angle")) {
        i64 value = 0;
        status = lex_int(fields, "min_angle", 0, 359, &value);
        if (status != ST_OK) {
            return status;
        }
        query->min_angle = value;
    }
    if (lex_has(fields, "max_angle")) {
        i64 value = 0;
        status = lex_int(fields, "max_angle", 0, 359, &value);
        if (status != ST_OK) {
            return status;
        }
        query->max_angle = value;
    }
    if (query->min_stops > query->max_stops || query->min_angle > query->max_angle) {
        return ST_BAD_RANGE;
    }
    if (lex_has(fields, "sort")) {
        char raw[8];
        lex_lower_copy(raw, sizeof(raw), lex_get(fields, "sort"));
        if (strcmp(raw, "id") != 0 && strcmp(raw, "stops") != 0 && strcmp(raw, "angle") != 0) {
            return ST_BAD_ARG;
        }
        snprintf(query->sort, sizeof(query->sort), "%s", raw);
    }
    if (lex_has(fields, "limit")) {
        i64 value = 0;
        status = lex_int(fields, "limit", 1, 100, &value);
        if (status != ST_OK) {
            return status;
        }
        query->limit = value;
    }
    if (lex_has(fields, "mode")) {
        char raw[8];
        lex_lower_copy(raw, sizeof(raw), lex_get(fields, "mode"));
        if (strcmp(raw, "list") != 0 && strcmp(raw, "stats") != 0) {
            return ST_BAD_ARG;
        }
        snprintf(query->mode, sizeof(query->mode), "%s", raw);
    }
    return ST_OK;
}

bool srch_match(const Gradient *gradient, const Query *query) {
    if (query->type[0] != '\0' && strcmp(gradient->type, query->type) != 0) {
        return false;
    }
    if (gradient->stop_count < query->min_stops || gradient->stop_count > query->max_stops) {
        return false;
    }
    if (gradient->angle < query->min_angle || gradient->angle > query->max_angle) {
        return false;
    }
    return true;
}

static const Gradient *row_of(const void *pointer) {
    return *(const Gradient *const *)pointer;
}

static int compare_id(const void *left, const void *right) {
    return strcmp(row_of(left)->id, row_of(right)->id);
}

static int compare_stops(const void *left, const void *right) {
    const Gradient *a = row_of(left);
    const Gradient *b = row_of(right);
    if (a->stop_count != b->stop_count) {
        return a->stop_count > b->stop_count ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_angle(const void *left, const void *right) {
    const Gradient *a = row_of(left);
    const Gradient *b = row_of(right);
    if (a->angle != b->angle) {
        return a->angle < b->angle ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_apply(const Gradient **candidates, int count, const Query *query,
               const Gradient **rows, int max_rows) {
    int kept = 0;
    for (int i = 0; i < count && kept < max_rows; i++) {
        if (srch_match(candidates[i], query)) {
            rows[kept] = candidates[i];
            kept += 1;
        }
    }
    if (strcmp(query->sort, "stops") == 0) {
        qsort((void *)rows, (size_t)kept, sizeof(const Gradient *), compare_stops);
    } else if (strcmp(query->sort, "angle") == 0) {
        qsort((void *)rows, (size_t)kept, sizeof(const Gradient *), compare_angle);
    } else {
        qsort((void *)rows, (size_t)kept, sizeof(const Gradient *), compare_id);
    }
    if (query->limit > 0 && (i64)kept > query->limit) {
        kept = (int)query->limit;
    }
    return kept;
}
