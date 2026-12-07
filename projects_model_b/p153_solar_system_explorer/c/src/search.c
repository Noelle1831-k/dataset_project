#include "common.h"

static int entity_compare(const Entity *left, const Entity *right,
                          const char *key, int descending) {
    int comparison = 0;
    if (strcmp(key, "name") == 0) {
        comparison = strcmp(left->name, right->name);
    } else {
        int64_t a = left->orbit_km;
        int64_t b = right->orbit_km;
        if (strcmp(key, "radius") == 0) {
            a = left->radius_km;
            b = right->radius_km;
        } else if (strcmp(key, "period") == 0) {
            a = left->period_days;
            b = right->period_days;
        }
        comparison = (a > b) - (a < b);
    }
    if (comparison != 0) {
        return descending ? -comparison : comparison;
    }
    return strcmp(left->id, right->id);
}

static void entity_sort(Entity *items, int count, const char *key, int descending) {
    for (int i = 1; i < count; ++i) {
        Entity value = items[i];
        int j = i - 1;
        while (j >= 0 && entity_compare(&items[j], &value, key, descending) > 0) {
            items[j + 1] = items[j];
            --j;
        }
        items[j + 1] = value;
    }
}

static int select_entities(Registry *registry, const char *kind, const char *parent,
                           Entity *selected) {
    int total = reg_snapshot(registry, selected, MAX_ENTITIES);
    int kept = 0;
    for (int i = 0; i < total; ++i) {
        if (kind != NULL && strcmp(selected[i].kind, kind) != 0) {
            continue;
        }
        if (parent != NULL && strcmp(selected[i].parent, parent) != 0) {
            continue;
        }
        selected[kept++] = selected[i];
    }
    return kept;
}

StatusCode srch_filter(Registry *registry, const Args *args) {
    static const char *allowed[] = {"kind", "parent", "sort", "order", "limit"};
    StatusCode status = lex_reject_unknown(args, allowed,
        (int)(sizeof(allowed) / sizeof(allowed[0])));
    if (status != ST_OK) {
        return status;
    }
    const char *kind = lex_opt(args, "kind");
    const char *parent = lex_opt(args, "parent");
    const char *sort_key = lex_opt(args, "sort");
    const char *order = lex_opt(args, "order");
    const char *limit_text = lex_opt(args, "limit");
    if (kind != NULL && !dom_kind_valid(kind)) {
        return ST_BAD_ARG;
    }
    if (sort_key == NULL) {
        sort_key = "orbit";
    }
    if (order == NULL) {
        order = "asc";
    }
    if (!(strcmp(sort_key, "orbit") == 0 || strcmp(sort_key, "radius") == 0
          || strcmp(sort_key, "period") == 0 || strcmp(sort_key, "name") == 0)
        || !(strcmp(order, "asc") == 0 || strcmp(order, "desc") == 0)) {
        return ST_BAD_ARG;
    }
    Entity selected[MAX_ENTITIES];
    int total = select_entities(registry, kind, parent, selected);
    entity_sort(selected, total, sort_key, strcmp(order, "desc") == 0);
    int limit = total;
    if (limit_text != NULL) {
        int64_t parsed = 0;
        if (lex_parse_i64(limit_text, 1, 1000, &parsed) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (parsed < limit) {
            limit = (int)parsed;
        }
    }
    printf("COUNT %d\n", limit);
    for (int i = 0; i < limit; ++i) {
        char line[MAX_OUTPUT];
        met_entity_line(&selected[i], -1, "BODY", line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *registry, const Args *args) {
    static const char *allowed[] = {"metric", "top", "kind", "parent"};
    StatusCode status = lex_reject_unknown(args, allowed,
        (int)(sizeof(allowed) / sizeof(allowed[0])));
    if (status != ST_OK) {
        return status;
    }
    const char *metric = lex_opt(args, "metric");
    if (metric == NULL || !(strcmp(metric, "radius") == 0
                            || strcmp(metric, "orbit") == 0
                            || strcmp(metric, "period") == 0)) {
        return ST_BAD_ARG;
    }
    const char *kind = lex_opt(args, "kind");
    const char *parent = lex_opt(args, "parent");
    const char *top_text = lex_opt(args, "top");
    if (kind != NULL && !dom_kind_valid(kind)) {
        return ST_BAD_ARG;
    }
    int top = 5;
    if (top_text != NULL) {
        int64_t parsed = 0;
        if (lex_parse_i64(top_text, 1, 100, &parsed) != ST_OK) {
            return ST_BAD_ARG;
        }
        top = (int)parsed;
    }
    Entity selected[MAX_ENTITIES];
    int total = select_entities(registry, kind, parent, selected);
    entity_sort(selected, total, metric, 1);
    int64_t values[MAX_ENTITIES];
    for (int i = 0; i < total; ++i) {
        dom_metric_value(&selected[i], metric, &values[i]);
    }
    int shown = top < total ? top : total;
    printf("COUNT %d\n", shown);
    for (int i = 0; i < shown; ++i) {
        int64_t value = 0;
        dom_metric_value(&selected[i], metric, &value);
        printf("RANK %d id=%s name=%s %s=%" PRId64 "\n",
               i + 1, selected[i].id, selected[i].name, metric, value);
    }
    MetricStats stats;
    met_compute_stats(values, total, &stats);
    char line[MAX_OUTPUT];
    met_stats_line(metric, &stats, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}
