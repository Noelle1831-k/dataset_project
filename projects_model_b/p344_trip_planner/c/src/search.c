#include "common.h"

typedef struct {
    int has_origin, has_destination, has_mode, has_max_cost;
    int has_max_time, has_min_distance;
    char origin[MAX_TOKEN], destination[MAX_TOKEN], mode[16];
    int64_t max_cost, max_time, min_distance, limit;
    int sort_kind;
} FilterQuery;

static int srch_active_sort;

static int srch_compare(const void *left, const void *right) {
    const Route *a = left;
    const Route *b = right;
    int64_t score_a = dom_score(a), score_b = dom_score(b);
    if (srch_active_sort == 0) {
        if (score_a != score_b) return score_a > score_b ? -1 : 1;
        if (a->duration != b->duration) return a->duration < b->duration ? -1 : 1;
        if (a->cost != b->cost) return a->cost < b->cost ? -1 : 1;
        return strcmp(a->id, b->id);
    }
    if (srch_active_sort == 1) {
        if (a->duration != b->duration) return a->duration < b->duration ? -1 : 1;
        if (a->cost != b->cost) return a->cost < b->cost ? -1 : 1;
        return strcmp(a->id, b->id);
    }
    if (srch_active_sort == 2) {
        if (a->cost != b->cost) return a->cost < b->cost ? -1 : 1;
        if (a->duration != b->duration) return a->duration < b->duration ? -1 : 1;
        return strcmp(a->id, b->id);
    }
    if (srch_active_sort == 3) {
        if (a->distance != b->distance) return a->distance < b->distance ? -1 : 1;
        return strcmp(a->id, b->id);
    }
    return strcmp(a->id, b->id);
}

static int srch_copy_token(char *target, size_t size, const char *source) {
    size_t length = strlen(source);
    if (length >= size) return 0;
    memcpy(target, source, length + 1);
    return 1;
}

static StatusCode srch_parse_query(char tokens[][MAX_TOKEN], int count, FilterQuery *query) {
    memset(query, 0, sizeof(*query));
    query->limit = 5;
    query->sort_kind = 0;
    int seen[8] = {0};
    for (int i = 0; i < count; ++i) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || equals == tokens[i]) return ST_BAD_ARG;
        *equals = '\0';
        const char *key = tokens[i];
        const char *raw = equals + 1;
        int kind = -1;
        if (strcmp(key, "origin") == 0) kind = 0;
        else if (strcmp(key, "destination") == 0) kind = 1;
        else if (strcmp(key, "mode") == 0) kind = 2;
        else if (strcmp(key, "max_cost") == 0) kind = 3;
        else if (strcmp(key, "max_time") == 0) kind = 4;
        else if (strcmp(key, "min_distance") == 0) kind = 5;
        else if (strcmp(key, "sort") == 0) kind = 6;
        else if (strcmp(key, "limit") == 0) kind = 7;
        if (kind < 0 || seen[kind]) return ST_BAD_ARG;
        seen[kind] = 1;
        int64_t value;
        if (kind == 0 || kind == 1) {
            if (!lex_identifier(raw)) return ST_BAD_ARG;
            if (kind == 0) { query->has_origin = 1; srch_copy_token(query->origin, MAX_TOKEN, raw); }
            else { query->has_destination = 1; srch_copy_token(query->destination, MAX_TOKEN, raw); }
        } else if (kind == 2) {
            if (!dom_mode_valid(raw)) return ST_BAD_ARG;
            query->has_mode = 1;
            srch_copy_token(query->mode, sizeof(query->mode), raw);
        } else if (kind == 3) {
            if (lex_integer(raw, 0, 10000000, &value) != ST_OK) return ST_BAD_ARG;
            query->has_max_cost = 1; query->max_cost = value;
        } else if (kind == 4) {
            if (lex_integer(raw, 1, 100000, &value) != ST_OK) return ST_BAD_ARG;
            query->has_max_time = 1; query->max_time = value;
        } else if (kind == 5) {
            if (lex_integer(raw, 1, 100000, &value) != ST_OK) return ST_BAD_ARG;
            query->has_min_distance = 1; query->min_distance = value;
        } else if (kind == 6) {
            if (strcmp(raw, "score") == 0) query->sort_kind = 0;
            else if (strcmp(raw, "time") == 0) query->sort_kind = 1;
            else if (strcmp(raw, "cost") == 0) query->sort_kind = 2;
            else if (strcmp(raw, "distance") == 0) query->sort_kind = 3;
            else if (strcmp(raw, "id") == 0) query->sort_kind = 4;
            else return ST_BAD_ARG;
        } else {
            if (lex_integer(raw, 1, 50, &value) != ST_OK) return ST_BAD_ARG;
            query->limit = value;
        }
    }
    return ST_OK;
}

static int srch_matches(const Route *route, const FilterQuery *query) {
    if (query->has_origin && strcmp(route->origin, query->origin) != 0) return 0;
    if (query->has_destination && strcmp(route->destination, query->destination) != 0) return 0;
    if (query->has_mode && strcmp(route->mode, query->mode) != 0) return 0;
    if (query->has_max_cost && route->cost > query->max_cost) return 0;
    if (query->has_max_time && route->duration > query->max_time) return 0;
    if (query->has_min_distance && route->distance < query->min_distance) return 0;
    return 1;
}

void srch_filter(const Registry *registry, char tokens[][MAX_TOKEN], int count) {
    FilterQuery query;
    if (srch_parse_query(tokens, count, &query) != ST_OK) {
        printf("ERR BAD_ARG\n");
        return;
    }
    size_t capacity = registry->count == 0 ? 1 : registry->count;
    Route *rows = malloc(capacity * sizeof(Route));
    if (rows == NULL) return;
    size_t found = 0;
    for (size_t i = 0; i < registry->count; ++i) {
        if (srch_matches(&registry->items[i], &query)) rows[found++] = registry->items[i];
    }
    srch_active_sort = query.sort_kind;
    qsort(rows, found, sizeof(Route), srch_compare);
    if (found == 0) printf("NONE\n");
    for (size_t i = 0; i < found && (int64_t)i < query.limit; ++i) {
        char line[512];
        met_render_route(&rows[i], line, sizeof(line));
        printf("%s\n", line);
    }
    free(rows);
}

void srch_plan(const Registry *registry, char tokens[][MAX_TOKEN], int count) {
    if (count != 4 && count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    int64_t budget, max_minutes, limit = 3;
    int valid = lex_integer(tokens[2], 0, 10000000, &budget) == ST_OK &&
                lex_integer(tokens[3], 1, 100000, &max_minutes) == ST_OK;
    if (count == 5) valid = valid && lex_integer(tokens[4], 1, 10, &limit) == ST_OK;
    if (!lex_identifier(tokens[0]) || !lex_identifier(tokens[1]) || !valid) {
        printf("ERR BAD_ARG\n");
        return;
    }
    size_t capacity = registry->count == 0 ? 1 : registry->count;
    Route *rows = malloc(capacity * sizeof(Route));
    if (rows == NULL) return;
    size_t found = 0;
    for (size_t i = 0; i < registry->count; ++i) {
        const Route *route = &registry->items[i];
        if (strcmp(route->origin, tokens[0]) == 0 &&
            strcmp(route->destination, tokens[1]) == 0 &&
            route->cost <= budget && route->duration <= max_minutes) {
            rows[found++] = *route;
        }
    }
    srch_active_sort = 0;
    qsort(rows, found, sizeof(Route), srch_compare);
    if (found == 0) printf("NONE\n");
    for (size_t i = 0; i < found && (int64_t)i < limit; ++i) {
        char line[512];
        met_render_plan((int)i + 1, &rows[i], line, sizeof(line));
        printf("%s\n", line);
    }
    free(rows);
}
