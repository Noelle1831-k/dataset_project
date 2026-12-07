#include "common.h"

static bool is_sort_key(const char *key) {
    static const char *const keys[] = {"id", "dest", "year", "days", "cost", "rating", "photos", "activity"};
    size_t i;
    for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) if (strcmp(key, keys[i]) == 0) return true;
    return false;
}

static bool is_filter_key(const char *key) {
    static const char *const keys[] = {"activity", "status", "year", "min_rating", "max_rating",
        "min_days", "max_days", "max_cost", "sort", "order", "top"};
    size_t i;
    for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) if (strcmp(key, keys[i]) == 0) return true;
    return false;
}

static int64_t numeric_value(const Trip *trip, const char *key) {
    if (strcmp(key, "year") == 0) return trip->year;
    if (strcmp(key, "days") == 0) return trip->days;
    if (strcmp(key, "cost") == 0) return trip->cost;
    if (strcmp(key, "rating") == 0) return trip->rating;
    return trip->photos;
}

static int trip_compare(const Trip *left, const Trip *right, const char *key, bool descending) {
    int primary = 0;
    if (strcmp(key, "id") == 0 || strcmp(key, "dest") == 0 || strcmp(key, "activity") == 0) {
        const char *lv = strcmp(key, "id") == 0 ? left->id : strcmp(key, "dest") == 0 ? left->dest : left->activity;
        const char *rv = strcmp(key, "id") == 0 ? right->id : strcmp(key, "dest") == 0 ? right->dest : right->activity;
        primary = strcmp(lv, rv);
        if (descending) primary = -primary;
    } else {
        int64_t lv = numeric_value(left, key);
        int64_t rv = numeric_value(right, key);
        if (lv != rv) primary = (descending ? lv > rv : lv < rv) ? -1 : 1;
    }
    if (primary != 0) return primary;
    return strcmp(left->id, right->id);
}

static void sort_rows(Trip *rows, int count, const char *key, bool descending) {
    int i;
    for (i = 1; i < count; i++) {
        Trip current = rows[i];
        int j = i - 1;
        while (j >= 0 && trip_compare(&rows[j], &current, key, descending) > 0) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = current;
    }
}

StatusCode srch_filter(const Trip *trips, int count, const Field *fields, int field_count,
                       Trip *out, int *out_count) {
    int i;
    int64_t year = 0, min_rating = 0, max_rating = 0, min_days = 0, max_days = 0, max_cost = 0, top = 0;
    bool has_year = false, has_min_rating = false, has_max_rating = false;
    bool has_min_days = false, has_max_days = false, has_max_cost = false, has_top = false;
    const Field *field;
    const char *sort_key = "id";
    const char *order = "asc";
    int selected_count = 0;
    StatusCode status;
    for (i = 0; i < field_count; i++) if (!is_filter_key(fields[i].key)) return ST_BAD_ARG;
    field = lex_find(fields, field_count, "activity");
    if (field != NULL) {
        bool found = false;
        int k;
        for (k = 0; k < 5; k++) if (strcmp(field->value, dom_activities[k]) == 0) found = true;
        if (!found) return ST_BAD_ARG;
    }
    field = lex_find(fields, field_count, "status");
    if (field != NULL && strcmp(field->value, "past") != 0 && strcmp(field->value, "future") != 0) {
        return ST_BAD_ARG;
    }
    field = lex_find(fields, field_count, "year");
    if (field != NULL) { status = (StatusCode)lex_parse_int(field->value, 1900, 2100, &year); if (status != ST_OK) return status; has_year = true; }
    field = lex_find(fields, field_count, "min_rating");
    if (field != NULL) { status = (StatusCode)lex_parse_int(field->value, 0, 10000, &min_rating); if (status != ST_OK) return status; has_min_rating = true; }
    field = lex_find(fields, field_count, "max_rating");
    if (field != NULL) { status = (StatusCode)lex_parse_int(field->value, 0, 10000, &max_rating); if (status != ST_OK) return status; has_max_rating = true; }
    field = lex_find(fields, field_count, "min_days");
    if (field != NULL) { status = (StatusCode)lex_parse_int(field->value, 1, 365, &min_days); if (status != ST_OK) return status; has_min_days = true; }
    field = lex_find(fields, field_count, "max_days");
    if (field != NULL) { status = (StatusCode)lex_parse_int(field->value, 1, 365, &max_days); if (status != ST_OK) return status; has_max_days = true; }
    field = lex_find(fields, field_count, "max_cost");
    if (field != NULL) { status = (StatusCode)lex_parse_int(field->value, 0, 100000000, &max_cost); if (status != ST_OK) return status; has_max_cost = true; }
    field = lex_find(fields, field_count, "top");
    if (field != NULL) { status = (StatusCode)lex_parse_int(field->value, 1, 100, &top); if (status != ST_OK) return status; has_top = true; }
    field = lex_find(fields, field_count, "sort");
    if (field != NULL) sort_key = field->value;
    if (!is_sort_key(sort_key)) return ST_BAD_ARG;
    field = lex_find(fields, field_count, "order");
    if (field != NULL) order = field->value;
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) return ST_BAD_ARG;
    for (i = 0; i < count; i++) {
        const Trip *trip = &trips[i];
        if (lex_find(fields, field_count, "activity") != NULL && strcmp(trip->activity, lex_find(fields, field_count, "activity")->value) != 0) continue;
        if (lex_find(fields, field_count, "status") != NULL && strcmp(dom_status(trip), lex_find(fields, field_count, "status")->value) != 0) continue;
        if (has_year && trip->year != year) continue;
        if (has_min_rating && trip->rating < min_rating) continue;
        if (has_max_rating && trip->rating > max_rating) continue;
        if (has_min_days && trip->days < min_days) continue;
        if (has_max_days && trip->days > max_days) continue;
        if (has_max_cost && trip->cost > max_cost) continue;
        out[selected_count++] = *trip;
    }
    sort_rows(out, selected_count, sort_key, strcmp(order, "desc") == 0);
    if (has_top && (int)top < selected_count) selected_count = (int)top;
    *out_count = selected_count;
    return ST_OK;
}

StatusCode srch_leaderboard(const Trip *trips, int count, const Field *fields, int field_count,
                            char *metric, size_t metric_cap, Trip *out, int *out_count) {
    int i;
    int64_t top = 10;
    const Field *field;
    for (i = 0; i < field_count; i++) {
        if (strcmp(fields[i].key, "key") != 0 && strcmp(fields[i].key, "top") != 0) return ST_BAD_ARG;
    }
    field = lex_find(fields, field_count, "key");
    snprintf(metric, metric_cap, "%s", field == NULL ? "rating" : field->value);
    if (strcmp(metric, "rating") != 0 && strcmp(metric, "cost") != 0 &&
        strcmp(metric, "days") != 0 && strcmp(metric, "photos") != 0) return ST_BAD_ARG;
    field = lex_find(fields, field_count, "top");
    if (field != NULL) {
        StatusCode status = (StatusCode)lex_parse_int(field->value, 1, 100, &top);
        if (status != ST_OK) return status;
    }
    for (i = 0; i < count; i++) out[i] = trips[i];
    sort_rows(out, count, metric, true);
    if ((int)top < count) count = (int)top;
    *out_count = count;
    return ST_OK;
}
