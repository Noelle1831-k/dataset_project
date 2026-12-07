#include "common.h"

static int srch_key = 0;
static int srch_desc = 0;

static const char *query_text(const Line *line, const char *key, const char *fallback) {
    const char *value = lex_text(line, key);
    return value == NULL ? fallback : value;
}

StatusCode srch_query(const Line *line, RouteQuery *query) {
    const char *value;
    StatusCode status;
    memset(query, 0, sizeof(*query));
    query->min_minutes = 1;
    query->max_minutes = 1440;
    query->max_fare = 100000;
    snprintf(query->sort_key, sizeof(query->sort_key), "id");
    snprintf(query->order, sizeof(query->order), "asc");
    query->limit = 100;
    if (lex_has(line, "id")) {
        query->has_id = true;
        snprintf(query->id, sizeof(query->id), "%s", lex_text(line, "id"));
    }
    if (lex_has(line, "mode")) {
        query->has_mode = true;
        if (dom_mode(lex_text(line, "mode"), query->mode) != ST_OK) return ST_BAD_ARG;
    }
    if (lex_has(line, "status")) {
        query->has_status = true;
        if (dom_status(lex_text(line, "status"), query->status) != ST_OK) return ST_BAD_ARG;
    }
    if (lex_has(line, "from")) {
        query->has_origin = true;
        snprintf(query->origin, sizeof(query->origin), "%s", lex_text(line, "from"));
    }
    if (lex_has(line, "to")) {
        query->has_target = true;
        snprintf(query->target, sizeof(query->target), "%s", lex_text(line, "to"));
    }
    status = lex_int(line, "min_minutes", false, 1, &query->min_minutes);
    if (status != ST_OK) return status;
    status = lex_int(line, "max_minutes", false, 1440, &query->max_minutes);
    if (status != ST_OK) return status;
    status = lex_int(line, "min_fare", false, 0, &query->min_fare);
    if (status != ST_OK) return status;
    status = lex_int(line, "max_fare", false, 100000, &query->max_fare);
    if (status != ST_OK) return status;
    status = lex_int(line, "limit", false, 100, &query->limit);
    if (status != ST_OK) return status;
    if (dom_check_int(query->min_minutes, 1, 1440, &query->min_minutes) != ST_OK ||
        dom_check_int(query->max_minutes, 1, 1440, &query->max_minutes) != ST_OK ||
        dom_check_int(query->min_fare, 0, 100000, &query->min_fare) != ST_OK ||
        dom_check_int(query->max_fare, 0, 100000, &query->max_fare) != ST_OK ||
        dom_check_int(query->limit, 1, 100, &query->limit) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = query_text(line, "sort", "id");
    if (strcmp(value, "minutes") != 0 && strcmp(value, "fare") != 0 &&
        strcmp(value, "distance") != 0 && strcmp(value, "id") != 0) {
        return ST_BAD_ARG;
    }
    snprintf(query->sort_key, sizeof(query->sort_key), "%s", value);
    value = query_text(line, "order", "asc");
    if (strcmp(value, "asc") != 0 && strcmp(value, "desc") != 0) return ST_BAD_ARG;
    snprintf(query->order, sizeof(query->order), "%s", value);
    if (query->min_minutes > query->max_minutes || query->min_fare > query->max_fare) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

bool srch_match(const Route *route, const RouteQuery *query) {
    if (query->has_id && strcmp(route->id, query->id) != 0) return false;
    if (query->has_mode && strcmp(route->mode, query->mode) != 0) return false;
    if (query->has_status && strcmp(route->status, query->status) != 0) return false;
    if (query->has_origin && strcmp(route->from, query->origin) != 0) return false;
    if (query->has_target && strcmp(route->to, query->target) != 0) return false;
    if (route->minutes < query->min_minutes || route->minutes > query->max_minutes) {
        return false;
    }
    if (route->fare < query->min_fare || route->fare > query->max_fare) return false;
    return true;
}

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const Route *left = (const Route *)left_ptr;
    const Route *right = (const Route *)right_ptr;
    int64_t left_value;
    int64_t right_value;
    int result;
    if (srch_key == 0) {
        result = strcmp(left->id, right->id);
        return srch_desc ? -result : result;
    }
    if (srch_key == 1) {
        left_value = left->minutes;
        right_value = right->minutes;
    } else if (srch_key == 2) {
        left_value = left->fare;
        right_value = right->fare;
    } else {
        left_value = left->distance;
        right_value = right->distance;
    }
    if (left_value != right_value) {
        if (srch_desc) return left_value > right_value ? -1 : 1;
        return left_value < right_value ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_select(const Registry *registry, const RouteQuery *query,
                       Route **selected, size_t *selected_count) {
    size_t matches = 0;
    size_t index;
    size_t write_index = 0;
    *selected = NULL;
    *selected_count = 0;
    for (index = 0; index < registry->route_count; index++) {
        if (srch_match(&registry->routes[index], query)) matches++;
    }
    if (matches == 0) return ST_OK;
    *selected = (Route *)malloc(matches * sizeof(Route));
    if (*selected == NULL) return ST_BAD_ARG;
    for (index = 0; index < registry->route_count; index++) {
        if (srch_match(&registry->routes[index], query)) {
            (*selected)[write_index++] = registry->routes[index];
        }
    }
    if (strcmp(query->sort_key, "id") == 0) srch_key = 0;
    else if (strcmp(query->sort_key, "minutes") == 0) srch_key = 1;
    else if (strcmp(query->sort_key, "fare") == 0) srch_key = 2;
    else srch_key = 3;
    srch_desc = strcmp(query->order, "desc") == 0;
    qsort(*selected, matches, sizeof(Route), srch_compare);
    if ((int64_t)matches > query->limit) matches = (size_t)query->limit;
    *selected_count = matches;
    return ST_OK;
}
