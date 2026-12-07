#include "common.h"

void list_init(SampleList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

void list_free(SampleList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

StatusCode list_push(SampleList *list, const Sample *sample) {
    Sample *grown = NULL;
    size_t capacity = 0;
    if (list->count == list->capacity) {
        capacity = list->capacity == 0 ? 16 : list->capacity * 2;
        grown = (Sample *)realloc(list->items, capacity * sizeof(Sample));
        if (grown == NULL) return ST_INTERNAL;
        list->items = grown;
        list->capacity = capacity;
    }
    list->items[list->count] = *sample;
    list->count += 1;
    return ST_OK;
}

static bool id_before(const Sample *left, const Sample *right) {
    return strcmp(left->id, right->id) < 0;
}

static bool ordered_before(const Sample *left, const Sample *right, const char *order) {
    int64_t primary = 0;
    if (strcmp(order, "value_asc") == 0) primary = left->value - right->value;
    else if (strcmp(order, "value_desc") == 0) primary = right->value - left->value;
    else if (strcmp(order, "score_asc") == 0) primary = dom_score(left) - dom_score(right);
    else if (strcmp(order, "score_desc") == 0) primary = dom_score(right) - dom_score(left);
    if (primary != 0) return primary < 0;
    return id_before(left, right);
}

static void sort_selection(SampleList *selection, const char *order) {
    size_t index = 0;
    for (index = 1; index < selection->count; index += 1) {
        Sample key = selection->items[index];
        size_t cursor = index;
        while (cursor > 0 && ordered_before(&key, &selection->items[cursor - 1], order)) {
            selection->items[cursor] = selection->items[cursor - 1];
            cursor -= 1;
        }
        selection->items[cursor] = key;
    }
}

StatusCode srch_group(const Registry *registry, const ParsedLine *parsed,
                      SampleList *selection, char group_label[GROUP_LIMIT + 1]) {
    static const char *const OPTIONAL[] = {"group"};
    size_t index = 0;
    char group[GROUP_LIMIT + 1];
    bool restricted = false;
    StatusCode code = lex_ensure(parsed, NULL, 0, OPTIONAL, 1);
    if (code != ST_OK) return code;
    if (lex_present(parsed, "group")) {
        code = lex_get_identifier(parsed, "group", GROUP_LIMIT, group, sizeof(group));
        if (code != ST_OK) return code;
        restricted = true;
        strcpy(group_label, group);
    } else {
        strcpy(group_label, "ALL");
    }
    for (index = 0; index < registry->count; index += 1) {
        if (restricted && strcmp(registry->items[index].group, group) != 0) continue;
        code = list_push(selection, &registry->items[index]);
        if (code != ST_OK) return code;
    }
    return ST_OK;
}

StatusCode srch_filter(const Registry *registry, const ParsedLine *parsed,
                       SampleList *selection) {
    static const char *const OPTIONAL[] = {"group", "min", "max", "order", "limit"};
    static const char *const ORDERS[] = {"value_asc", "value_desc", "score_asc",
                                         "score_desc", "id_asc"};
    size_t index = 0;
    int64_t low = -1000000;
    int64_t high = 1000000;
    int64_t limit = 1000;
    char group[GROUP_LIMIT + 1] = "";
    bool restricted = false;
    const char *order = NULL;
    StatusCode code = lex_ensure(parsed, NULL, 0, OPTIONAL, 5);
    if (code != ST_OK) return code;
    if (lex_present(parsed, "min")) {
        code = lex_get_int(parsed, "min", -1000000, 1000000, &low);
        if (code != ST_OK) return code;
    }
    if (lex_present(parsed, "max")) {
        code = lex_get_int(parsed, "max", -1000000, 1000000, &high);
        if (code != ST_OK) return code;
    }
    if (low > high) return ST_BAD_ARG;
    order = lex_choice(parsed, "order", ORDERS, 5, "id_asc");
    if (order == NULL) return ST_BAD_ARG;
    if (lex_present(parsed, "limit")) {
        code = lex_get_int(parsed, "limit", 0, 1000, &limit);
        if (code != ST_OK) return code;
    }
    if (lex_present(parsed, "group")) {
        code = lex_get_identifier(parsed, "group", GROUP_LIMIT, group, sizeof(group));
        if (code != ST_OK) return code;
        restricted = true;
    }
    for (index = 0; index < registry->count; index += 1) {
        const Sample *sample = &registry->items[index];
        if (restricted && strcmp(sample->group, group) != 0) continue;
        if (sample->value < low || sample->value > high) continue;
        code = list_push(selection, sample);
        if (code != ST_OK) return code;
    }
    sort_selection(selection, order);
    if ((size_t)limit < selection->count) selection->count = (size_t)limit;
    return ST_OK;
}

static void sort_ranked(SampleList *selection, const char *metric) {
    size_t index = 0;
    for (index = 1; index < selection->count; index += 1) {
        Sample key = selection->items[index];
        int64_t key_value = 0;
        size_t cursor = index;
        dom_metric_value(&key, metric, &key_value);
        while (cursor > 0) {
            int64_t prior_value = 0;
            dom_metric_value(&selection->items[cursor - 1], metric, &prior_value);
            if (prior_value > key_value) break;
            if (prior_value == key_value && !id_before(&key, &selection->items[cursor - 1])) break;
            selection->items[cursor] = selection->items[cursor - 1];
            cursor -= 1;
        }
        selection->items[cursor] = key;
    }
}

StatusCode srch_leaderboard(const Registry *registry, const ParsedLine *parsed,
                            SampleList *selection) {
    static const char *const REQUIRED[] = {"top"};
    static const char *const OPTIONAL[] = {"group", "metric"};
    static const char *const METRICS[] = {"score", "value", "weight"};
    size_t index = 0;
    int64_t top = 0;
    char group[GROUP_LIMIT + 1] = "";
    bool restricted = false;
    const char *metric = NULL;
    StatusCode code = lex_ensure(parsed, REQUIRED, 1, OPTIONAL, 2);
    if (code != ST_OK) return code;
    code = lex_get_int(parsed, "top", 1, 1000, &top);
    if (code != ST_OK) return code;
    metric = lex_choice(parsed, "metric", METRICS, 3, "score");
    if (metric == NULL) return ST_BAD_ARG;
    if (lex_present(parsed, "group")) {
        code = lex_get_identifier(parsed, "group", GROUP_LIMIT, group, sizeof(group));
        if (code != ST_OK) return code;
        restricted = true;
    }
    for (index = 0; index < registry->count; index += 1) {
        if (restricted && strcmp(registry->items[index].group, group) != 0) continue;
        code = list_push(selection, &registry->items[index]);
        if (code != ST_OK) return code;
    }
    sort_ranked(selection, metric);
    if ((size_t)top < selection->count) selection->count = (size_t)top;
    return ST_OK;
}
