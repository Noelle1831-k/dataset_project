#include "common.h"

static bool is_filter(const char *value) {
    return strcmp(value, "all") == 0 || strcmp(value, "flagged") == 0 || strcmp(value, "clean") == 0;
}

static bool is_sort(const char *value) {
    return strcmp(value, "id") == 0 || strcmp(value, "name") == 0
        || strcmp(value, "baseline") == 0 || strcmp(value, "points") == 0
        || strcmp(value, "anomalies") == 0 || strcmp(value, "score") == 0;
}

static bool is_order(const char *value) {
    return strcmp(value, "asc") == 0 || strcmp(value, "desc") == 0;
}

static int pair_slot(const Pairs *pairs, const char *key) {
    for (int i = 0; i < pairs->n; ++i) {
        if (strcmp(pairs->keys[i], key) == 0) return i;
    }
    return -1;
}

StatusCode srch_parse_query(const Pairs *pairs, Query *query) {
    static const char *const optional[] = {"filter", "sort", "order", "limit"};
    StatusCode status = lex_allow_keys(pairs, NULL, 0, optional, 4);
    if (status != ST_OK) return status;
    strcpy(query->filter, "all");
    strcpy(query->sort, "id");
    strcpy(query->order, "asc");
    query->limit = 100;
    int slot = pair_slot(pairs, "filter");
    if (slot >= 0) {
        strncpy(query->filter, pairs->vals[slot], sizeof(query->filter) - 1);
        query->filter[sizeof(query->filter) - 1] = '\0';
    }
    slot = pair_slot(pairs, "sort");
    if (slot >= 0) {
        strncpy(query->sort, pairs->vals[slot], sizeof(query->sort) - 1);
        query->sort[sizeof(query->sort) - 1] = '\0';
    }
    slot = pair_slot(pairs, "order");
    if (slot >= 0) {
        strncpy(query->order, pairs->vals[slot], sizeof(query->order) - 1);
        query->order[sizeof(query->order) - 1] = '\0';
    }
    slot = pair_slot(pairs, "limit");
    if (slot >= 0) {
        int64_t value = 0;
        status = lex_decode_int(pairs->vals[slot], 1, 100, &value);
        if (status != ST_OK) return status;
        query->limit = (int)value;
    }
    if (!is_filter(query->filter) || !is_sort(query->sort) || !is_order(query->order)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static int64_t sort_primary(const Entity *entity, const char *key) {
    if (strcmp(key, "baseline") == 0) return entity->baseline;
    if (strcmp(key, "points") == 0) return entity->npoints;
    if (strcmp(key, "anomalies") == 0) return dom_anomaly_count(entity);
    if (strcmp(key, "score") == 0) return met_entity_score(entity);
    return 0;
}

static int entity_compare(const Entity *left, const Entity *right,
                          const char *sort, const char *order) {
    int result = 0;
    if (strcmp(sort, "id") == 0) {
        result = strcmp(left->id, right->id);
    } else if (strcmp(sort, "name") == 0) {
        result = strcmp(left->name, right->name);
    } else {
        int64_t lv = sort_primary(left, sort);
        int64_t rv = sort_primary(right, sort);
        result = (lv < rv) ? -1 : (lv > rv) ? 1 : 0;
    }
    if (result == 0 && strcmp(sort, "id") != 0) return strcmp(left->id, right->id);
    return strcmp(order, "desc") == 0 ? -result : result;
}

static bool matches(const Entity *entity, const char *filter) {
    bool flagged = dom_anomaly_count(entity) > 0;
    if (strcmp(filter, "flagged") == 0) return flagged;
    if (strcmp(filter, "clean") == 0) return !flagged;
    return true;
}

int srch_select(const Registry *reg, const Query *query, Entity *rows) {
    Entity ordered[MAX_SERIES];
    int count = reg_ordered(reg, ordered);
    int selected = 0;
    for (int i = 0; i < count; ++i) {
        if (matches(&ordered[i], query->filter)) rows[selected++] = ordered[i];
    }
    for (int i = 1; i < selected; ++i) {
        Entity key = rows[i];
        int j = i - 1;
        while (j >= 0 && entity_compare(&rows[j], &key, query->sort, query->order) > 0) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    if (selected > query->limit) selected = query->limit;
    return selected;
}

void srch_list(const Registry *reg, const Pairs *pairs, Result *result) {
    Query query;
    StatusCode status = srch_parse_query(pairs, &query);
    if (status != ST_OK) {
        snprintf(result->text[result->count], RESULT_WIDTH, "ERR %s", lex_status_text(status));
        result->count += 1;
        return;
    }
    Entity rows[MAX_SERIES];
    int count = srch_select(reg, &query, rows);
    snprintf(result->text[result->count], RESULT_WIDTH, "OK LIST n=%d", count);
    result->count += 1;
    for (int i = 0; i < count; ++i) {
        met_render_item(&rows[i], result->text[result->count], RESULT_WIDTH);
        result->count += 1;
    }
}
