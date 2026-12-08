#include "common.h"

static int filter_key_index(const char *key) {
    if (strcmp(key, "minopacity") == 0) return 0;
    if (strcmp(key, "maxopacity") == 0) return 1;
    if (strcmp(key, "minposition") == 0) return 2;
    if (strcmp(key, "maxposition") == 0) return 3;
    if (strcmp(key, "direction") == 0) return 4;
    if (strcmp(key, "color") == 0) return 5;
    return -1;
}

const char *srch_parse_filters(char *tokens[], int count, FilterQuery *query) {
    bool seen[6] = {false, false, false, false, false, false};
    int index;
    memset(query, 0, sizeof(*query));
    query->min_opacity = 0;
    query->max_opacity = 10000;
    query->min_position = 0;
    query->max_position = 10000;
    for (index = 0; index < count; index++) {
        char *key;
        char *value;
        const char *error = lex_pair(tokens[index], &key, &value);
        int slot;
        if (error != NULL) return error;
        slot = filter_key_index(key);
        if (slot < 0) return "BAD_KEY";
        if (seen[slot]) return "DUP_KEY";
        seen[slot] = true;
        if (slot == 4) {
            error = lex_direction(value);
            if (error != NULL) return error;
            query->has_direction = true;
            strcpy(query->direction, value);
        } else if (slot == 5) {
            error = lex_color(value, query->color);
            if (error != NULL) return error;
            query->has_color = true;
        } else {
            int64_t number;
            error = lex_int(value, 0, 10000, &number);
            if (error != NULL) return error;
            if (slot == 0) query->min_opacity = number;
            if (slot == 1) query->max_opacity = number;
            if (slot == 2) query->min_position = number;
            if (slot == 3) query->max_position = number;
        }
    }
    if (query->min_opacity > query->max_opacity ||
        query->min_position > query->max_position) {
        return "RANGE";
    }
    return NULL;
}

bool srch_matches(const Entity *entity, const FilterQuery *query) {
    if (entity->opacity < query->min_opacity ||
        entity->opacity > query->max_opacity) return false;
    if (entity->position < query->min_position ||
        entity->position > query->max_position) return false;
    if (query->has_direction &&
        strcmp(entity->direction, query->direction) != 0) return false;
    if (query->has_color && strcmp(entity->color, query->color) != 0) return false;
    return true;
}

static int compare_position(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    if (a->position != b->position) return a->position < b->position ? -1 : 1;
    if (a->opacity != b->opacity) return a->opacity > b->opacity ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

static int compare_rank(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    int64_t sa = dom_strength(a);
    int64_t sb = dom_strength(b);
    if (sa != sb) return sa > sb ? -1 : 1;
    if (a->opacity != b->opacity) return a->opacity > b->opacity ? -1 : 1;
    return strcmp(a->ident, b->ident);
}

const char *srch_filter(const Registry *registry, char *tokens[], int count,
                        Entity *out, int capacity, int *out_count) {
    FilterQuery query;
    int index;
    int chosen = 0;
    const char *error = srch_parse_filters(tokens, count, &query);
    if (error != NULL) return error;
    for (index = 0; index < registry->count; index++) {
        if (srch_matches(&registry->items[index], &query)) {
            if (chosen >= capacity) return "FULL";
            out[chosen++] = registry->items[index];
        }
    }
    qsort(out, (size_t)chosen, sizeof(Entity), compare_position);
    *out_count = chosen;
    return NULL;
}

const char *srch_leaderboard(const Registry *registry, int64_t amount,
                             Entity *out, int capacity, int *out_count) {
    int index;
    int total = registry->count;
    if (total > capacity) return "FULL";
    for (index = 0; index < total; index++) {
        out[index] = registry->items[index];
    }
    qsort(out, (size_t)total, sizeof(Entity), compare_rank);
    if (amount < total) {
        total = (int)amount;
    }
    *out_count = total;
    return NULL;
}

void srch_ids(const Entity *entities, int count, char *out, size_t cap) {
    size_t used = 0;
    int index;
    if (cap == 0) return;
    if (count == 0) {
        snprintf(out, cap, "-");
        return;
    }
    for (index = 0; index < count && used + 1 < cap; index++) {
        size_t cursor;
        if (index > 0) out[used++] = ',';
        for (cursor = 0; entities[index].ident[cursor] != '\0' &&
                         used + 1 < cap; cursor++) {
            out[used++] = entities[index].ident[cursor];
        }
    }
    out[used] = '\0';
}
