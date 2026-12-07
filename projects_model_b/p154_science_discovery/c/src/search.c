#include "common.h"

static bool key_equals(const char *start, const char *equals, const char *name) {
    size_t len = (size_t)(equals - start);
    return strlen(name) == len && strncmp(start, name, len) == 0;
}

StatusCode srch_build_query(const char *tokens[], int n, Query *query) {
    memset(query, 0, sizeof(*query));
    query->min_score = 0;
    query->sort_mode = 0;
    query->limit = 10;
    bool seen_field = false;
    bool seen_state = false;
    bool seen_min = false;
    bool seen_sort = false;
    bool seen_limit = false;
    for (int i = 0; i < n; ++i) {
        const char *equals = strchr(tokens[i], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) return ST_BAD_ARG;
        const char *value = equals + 1;
        if (*value == '\0') return ST_BAD_ARG;
        if (key_equals(tokens[i], equals, "field")) {
            if (seen_field || !dom_valid_field(value)) return seen_field ? ST_BAD_ARG : ST_BAD_FIELD;
            seen_field = true;
            query->has_field = true;
            snprintf(query->field, FIELD_CAP, "%s", value);
        } else if (key_equals(tokens[i], equals, "status")) {
            if (seen_state) return ST_BAD_ARG;
            if (dom_state_from_name(value) < 0) return ST_BAD_STATE;
            seen_state = true;
            query->has_state = true;
            snprintf(query->state, FIELD_CAP, "%s", value);
        } else if (key_equals(tokens[i], equals, "min")) {
            if (seen_min || !lex_parse_int(value, 0, 1000000000, &query->min_score)) {
                return seen_min ? ST_BAD_ARG : ST_RANGE;
            }
            seen_min = true;
        } else if (key_equals(tokens[i], equals, "sort")) {
            if (seen_sort) return ST_BAD_ARG;
            if (strcmp(value, "score") == 0) query->sort_mode = 0;
            else if (strcmp(value, "id") == 0) query->sort_mode = 1;
            else return ST_BAD_ARG;
            seen_sort = true;
        } else if (key_equals(tokens[i], equals, "limit")) {
            int64_t limit = 0;
            if (seen_limit || !lex_parse_int(value, 1, 50, &limit)) {
                return seen_limit ? ST_BAD_ARG : ST_RANGE;
            }
            seen_limit = true;
            query->limit = (int)limit;
        } else {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static int cmp_score(const void *left, const void *right) {
    Entity *a = *(Entity *const *)left;
    Entity *b = *(Entity *const *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->id, b->id);
}

static int cmp_id(const void *left, const void *right) {
    Entity *a = *(Entity *const *)left;
    Entity *b = *(Entity *const *)right;
    return strcmp(a->id, b->id);
}

int srch_filter(Registry *registry, const Query *query, FilterResult *result) {
    Entity *candidates[REG_CAP];
    int found = 0;
    memset(result, 0, sizeof(*result));
    for (int i = 0; i < registry->count; ++i) {
        Entity *entity = &registry->items[i];
        if (!query->has_state) {
            if (entity->state == DOM_REMOVED) continue;
        } else if (strcmp(dom_state_name(entity->state), query->state) != 0) {
            continue;
        }
        if (query->has_field && strcmp(entity->field, query->field) != 0) continue;
        if (entity->score < query->min_score) continue;
        candidates[found] = entity;
        found += 1;
    }
    qsort(candidates, (size_t)found, sizeof(Entity *),
          query->sort_mode == 1 ? cmp_id : cmp_score);
    result->total = found;
    result->shown = found < query->limit ? found : query->limit;
    for (int i = 0; i < result->shown; ++i) result->rows[i] = *candidates[i];
    return 0;
}

int srch_format_row(const Entity *entity, char *line, size_t cap) {
    return snprintf(line, cap, "EXP %s %s %d %s %" PRId64 " %" PRId64 " %" PRId64 " %d",
                    entity->id, entity->field, entity->tier, dom_state_name(entity->state),
                    entity->score, entity->samples, entity->runs, entity->revision);
}
