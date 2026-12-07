#include "common.h"

#define FILTER_MIN (-1000000000LL)
#define FILTER_MAX 1000000000LL
#define DEFAULT_LIMIT 100LL
#define MAX_LIMIT 1000LL

typedef enum { SK_ID = 0, SK_MARGIN, SK_REVENUE, SK_PROFIT } SortKind;

static int64_t metric_value(const Entity *entity, SortKind key) {
    if (key == SK_REVENUE) {
        return entity->revenue;
    }
    if (key == SK_PROFIT) {
        return dom_profit(entity);
    }
    if (key == SK_MARGIN) {
        return dom_margin_bps(entity->revenue, entity->cost);
    }
    return dom_profit(entity);
}

static int compare_entity(const Entity *left, const Entity *right, SortKind key,
                          bool descending) {
    int direction = 0;
    if (key == SK_ID) {
        direction = strcmp(left->id, right->id);
        return descending ? -direction : direction;
    }
    int64_t left_value = metric_value(left, key);
    int64_t right_value = metric_value(right, key);
    if (left_value < right_value) {
        direction = -1;
    } else if (left_value > right_value) {
        direction = 1;
    }
    if (direction == 0) {
        return strcmp(left->id, right->id);
    }
    return descending ? -direction : direction;
}

static void sort_entities(const Entity **items, size_t count, SortKind key,
                          bool descending) {
    for (size_t i = 1; i < count; ++i) {
        const Entity *selected = items[i];
        size_t j = i;
        while (j > 0 && compare_entity(items[j - 1], selected, key, descending) > 0) {
            items[j] = items[j - 1];
            j -= 1;
        }
        items[j] = selected;
    }
}

static void print_row(const Entity *entity) {
    printf("ROW id=%s revenue=%" PRId64 " cost=%" PRId64 " profit=%" PRId64
           " margin_bps=%" PRId64 " grade=%s\n",
           entity->id, entity->revenue, entity->cost, dom_profit(entity),
           dom_margin_bps(entity->revenue, entity->cost),
           dom_grade(dom_profit(entity), dom_margin_bps(entity->revenue, entity->cost)));
}

StatusCode srch_filter(Registry *registry, const ParsedLine *line) {
    const char *const keys[] = {"min_bps", "max_bps", "sort", "order", "limit"};
    const char *const sort_names[] = {"margin", "revenue", "profit", "id"};
    const char *const order_names[] = {"asc", "desc"};
    const Entity *items[MAX_ENTITIES];
    const Entity *selected[MAX_ENTITIES];
    int64_t minimum = FILTER_MIN;
    int64_t maximum = FILTER_MAX;
    int64_t limit = DEFAULT_LIMIT;
    char sort_text[16];
    char order_text[16];
    size_t selected_count = 0;
    SortKind key = SK_ID;
    bool descending;
    StatusCode status = lex_check_keys(line, keys, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_i64(line, "min_bps", false, FILTER_MIN, FILTER_MIN, FILTER_MAX, &minimum);
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_i64(line, "max_bps", false, FILTER_MAX, FILTER_MIN, FILTER_MAX, &maximum);
    if (status != ST_OK) {
        return status;
    }
    if (minimum > maximum) {
        return ST_BOUNDS;
    }
    status = lex_read_choice(line, "sort", sort_names, 4, "id", sort_text, sizeof(sort_text));
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_choice(line, "order", order_names, 2, "asc", order_text, sizeof(order_text));
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_i64(line, "limit", false, DEFAULT_LIMIT, 1, MAX_LIMIT, &limit);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(sort_text, "margin") == 0) {
        key = SK_MARGIN;
    } else if (strcmp(sort_text, "revenue") == 0) {
        key = SK_REVENUE;
    } else if (strcmp(sort_text, "profit") == 0) {
        key = SK_PROFIT;
    }
    descending = strcmp(order_text, "desc") == 0;
    if (reg_count(registry) == 0) {
        return ST_EMPTY;
    }
    for (size_t i = 0; i < reg_count(registry); ++i) {
        const Entity *entity = &registry->items[i];
        int64_t bps = dom_margin_bps(entity->revenue, entity->cost);
        if (minimum <= bps && bps <= maximum) {
            selected[selected_count] = entity;
            selected_count += 1;
        }
    }
    if (selected_count == 0) {
        return ST_EMPTY;
    }
    for (size_t i = 0; i < selected_count; ++i) {
        items[i] = selected[i];
    }
    sort_entities(items, selected_count, key, descending);
    printf("FILTER count=%d\n", (int)selected_count);
    size_t rows = selected_count;
    if (limit < (int64_t)rows) {
        rows = (size_t)limit;
    }
    for (size_t i = 0; i < rows; ++i) {
        print_row(items[i]);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *registry, const ParsedLine *line) {
    const char *const keys[] = {"top", "metric", "order"};
    const char *const metric_names[] = {"margin", "profit", "revenue"};
    const char *const order_names[] = {"asc", "desc"};
    const Entity *items[MAX_ENTITIES];
    int64_t top = 3;
    int64_t shown;
    char metric_text[16];
    char order_text[16];
    SortKind key = SK_MARGIN;
    bool descending;
    StatusCode status = lex_check_keys(line, keys, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_i64(line, "top", false, 3, 1, 100, &top);
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_choice(line, "metric", metric_names, 3, "margin",
                             metric_text, sizeof(metric_text));
    if (status != ST_OK) {
        return status;
    }
    status = lex_read_choice(line, "order", order_names, 2, "desc",
                             order_text, sizeof(order_text));
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(metric_text, "profit") == 0) {
        key = SK_PROFIT;
    } else if (strcmp(metric_text, "revenue") == 0) {
        key = SK_REVENUE;
    }
    descending = strcmp(order_text, "desc") == 0;
    if (reg_count(registry) == 0) {
        return ST_EMPTY;
    }
    for (size_t i = 0; i < reg_count(registry); ++i) {
        items[i] = &registry->items[i];
    }
    sort_entities(items, reg_count(registry), key, descending);
    shown = top < (int64_t)reg_count(registry) ? top : (int64_t)reg_count(registry);
    printf("LEADERBOARD metric=%s order=%s count=%" PRId64 "\n",
           metric_text, order_text, shown);
    for (int64_t i = 0; i < shown; ++i) {
        printf("RANK rank=%" PRId64 " id=%s value=%" PRId64 "\n",
               i + 1, items[i]->id, metric_value(items[i], key));
    }
    return ST_OK;
}
