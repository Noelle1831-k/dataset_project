#include "common.h"

static bool search_sort_key_ok(const char *key)
{
    return strcmp(key, "score") == 0 || strcmp(key, "id") == 0 ||
           strcmp(key, "name") == 0 || strcmp(key, "goals") == 0 ||
           strcmp(key, "assists") == 0 || strcmp(key, "saves") == 0;
}

static bool search_metric_ok(const char *metric)
{
    return strcmp(metric, "score") == 0 || strcmp(metric, "goals") == 0 ||
           strcmp(metric, "assists") == 0 || strcmp(metric, "saves") == 0;
}

static int search_text_cmp(const char *left, const char *right)
{
    int result = strcmp(left, right);
    if (result < 0) {
        return -1;
    }
    if (result > 0) {
        return 1;
    }
    return 0;
}

static int search_filter_cmp(Player *left, Player *right,
                             const char *key, bool descending)
{
    int primary = 0;
    if (strcmp(key, "id") == 0) {
        primary = search_text_cmp(left->pid, right->pid);
    } else if (strcmp(key, "name") == 0) {
        primary = search_text_cmp(left->name, right->name);
    } else {
        int64_t diff = dom_metric(left, key) - dom_metric(right, key);
        if (diff < 0) {
            primary = -1;
        } else if (diff > 0) {
            primary = 1;
        }
    }
    if (primary != 0) {
        return descending ? -primary : primary;
    }
    return search_text_cmp(left->pid, right->pid);
}

static void search_sort_filter(PlayerPtr *items, int count,
                               const char *key, bool descending)
{
    int index;
    for (index = 1; index < count; ++index) {
        Player *held = items[index];
        int cursor = index - 1;
        while (cursor >= 0 &&
               search_filter_cmp(items[cursor], held, key, descending) > 0) {
            items[cursor + 1] = items[cursor];
            cursor -= 1;
        }
        items[cursor + 1] = held;
    }
}

static int search_leader_cmp(Player *left, Player *right, const char *metric)
{
    int64_t left_value = dom_metric(left, metric);
    int64_t right_value = dom_metric(right, metric);
    if (left_value > right_value) {
        return -1;
    }
    if (left_value < right_value) {
        return 1;
    }
    return search_text_cmp(left->pid, right->pid);
}

static void search_sort_leader(PlayerPtr *items, int count, const char *metric)
{
    int index;
    for (index = 1; index < count; ++index) {
        Player *held = items[index];
        int cursor = index - 1;
        while (cursor >= 0 && search_leader_cmp(items[cursor], held, metric) > 0) {
            items[cursor + 1] = items[cursor];
            cursor -= 1;
        }
        items[cursor + 1] = held;
    }
}

StatusCode search_filter(Registry *reg, const ParsedLine *parsed,
                          FilterResult *result)
{
    const char *allowed[] = {"sport", "role", "min_score", "max_score",
                             "sort", "order", "limit"};
    const char *raw_sport;
    const char *raw_role;
    const char *sort_key;
    const char *order;
    char sport[SPORT_CAP];
    char role[ROLE_CAP];
    int64_t minimum = 0;
    int64_t maximum = 10000000;
    int64_t limit = 100;
    bool has_sport = false;
    bool has_role = false;
    int index;

    memset(result, 0, sizeof(*result));
    if (lex_check_keys(parsed, allowed, 7) != ST_OK) {
        return ST_BAD_ARG;
    }
    raw_sport = lex_get(parsed, "sport");
    raw_role = lex_get(parsed, "role");
    if (raw_sport != NULL) {
        if (lex_validate_sport(raw_sport, sport) != ST_OK) {
            return ST_BAD_ARG;
        }
        has_sport = true;
    }
    if (raw_role != NULL) {
        if (lex_validate_role(raw_role, role) != ST_OK) {
            return ST_BAD_ARG;
        }
        has_role = true;
    }
    {
        const char *raw = lex_get(parsed, "min_score");
        if (raw != NULL && lex_uint(raw, 10000000, &minimum) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    {
        const char *raw = lex_get(parsed, "max_score");
        if (raw != NULL && lex_uint(raw, 10000000, &maximum) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    if (minimum > maximum) {
        return ST_BAD_RANGE;
    }
    sort_key = lex_get(parsed, "sort");
    if (sort_key == NULL) {
        sort_key = "score";
    }
    order = lex_get(parsed, "order");
    if (order == NULL) {
        order = "desc";
    }
    if (!search_sort_key_ok(sort_key) ||
        (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0)) {
        return ST_BAD_ARG;
    }
    {
        const char *raw = lex_get(parsed, "limit");
        if (raw != NULL && lex_uint(raw, 100, &limit) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < reg->count; ++index) {
        Player *player = &reg->items[index];
        if (has_sport && strcmp(player->sport, sport) != 0) {
            continue;
        }
        if (has_role && strcmp(player->role, role) != 0) {
            continue;
        }
        {
            int64_t score = dom_score(player);
            if (score < minimum || score > maximum) {
                continue;
            }
        }
        result->matched[result->matched_count] = player;
        result->matched_count += 1;
    }
    search_sort_filter(result->matched, result->matched_count, sort_key,
                        strcmp(order, "desc") == 0);
    result->shown_count = result->matched_count;
    if (limit < result->shown_count) {
        result->shown_count = (int)limit;
    }
    for (index = 0; index < result->shown_count; ++index) {
        result->shown[index] = result->matched[index];
    }
    return ST_OK;
}

StatusCode search_leaderboard(Registry *reg, const ParsedLine *parsed,
                              LeaderResult *result)
{
    const char *allowed[] = {"sport", "metric", "limit"};
    const char *raw_sport;
    const char *metric;
    char sport[SPORT_CAP];
    int64_t limit = 5;
    bool has_sport = false;
    int index;

    memset(result, 0, sizeof(*result));
    if (lex_check_keys(parsed, allowed, 3) != ST_OK) {
        return ST_BAD_ARG;
    }
    raw_sport = lex_get(parsed, "sport");
    if (raw_sport != NULL) {
        if (lex_validate_sport(raw_sport, sport) != ST_OK) {
            return ST_BAD_ARG;
        }
        has_sport = true;
    }
    metric = lex_get(parsed, "metric");
    if (metric == NULL) {
        metric = "score";
    }
    if (!search_metric_ok(metric)) {
        return ST_BAD_ARG;
    }
    {
        const char *raw = lex_get(parsed, "limit");
        if (raw != NULL && lex_uint(raw, 50, &limit) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < reg->count; ++index) {
        Player *player = &reg->items[index];
        if (has_sport && strcmp(player->sport, sport) != 0) {
            continue;
        }
        result->pool[result->pool_count] = player;
        result->pool_count += 1;
    }
    search_sort_leader(result->pool, result->pool_count, metric);
    result->shown_count = result->pool_count;
    if (limit < result->shown_count) {
        result->shown_count = (int)limit;
    }
    for (index = 0; index < result->shown_count; ++index) {
        result->shown[index] = result->pool[index];
    }
    strcpy(result->metric, metric);
    return ST_OK;
}
