#include "common.h"

static const char *METRICS[] = {"impact", "points", "assists", "minutes", "efficiency"};
static const char *SPORTS[] = {"basketball", "football", "tennis", "running"};

static bool contains(const char *values[], int count, const char *needle) {
    for (int index = 0; index < count; index++) {
        if (strcmp(values[index], needle) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode srch_parse_leaderboard(const Parsed *parsed, LeaderboardQuery *query) {
    static const char *required[] = {"metric", "top"};
    static const char *allowed[] = {"metric", "top", "sport", "min_games"};
    StatusCode status = lex_require(parsed, required, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_unknown(parsed, allowed, 4);
    if (status != ST_OK) {
        return status;
    }
    memset(query, 0, sizeof(LeaderboardQuery));
    const char *metric = lex_get(parsed, "metric");
    if (!contains(METRICS, 5, metric)) {
        return err_status(ST_BAD_ARG, "metric=%s", metric);
    }
    snprintf(query->metric, sizeof(query->metric), "%s", metric);
    status = lex_parse_int(lex_get(parsed, "top"), 1, 50, "top", &query->top);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(parsed, "sport")) {
        const char *sport = lex_get(parsed, "sport");
        if (!contains(SPORTS, 4, sport)) {
            return err_status(ST_BAD_ARG, "sport=%s", sport);
        }
        query->has_sport = true;
        snprintf(query->sport, sizeof(query->sport), "%s", sport);
    }
    if (lex_has(parsed, "min_games")) {
        status = lex_parse_int(lex_get(parsed, "min_games"), 0, 1000,
                               "min_games", &query->min_games);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

StatusCode srch_parse_report(const Parsed *parsed, ReportQuery *query) {
    static const char *allowed_id[] = {"id"};
    static const char *allowed_summary[] = {"scope", "sport", "min_games"};
    static const char *required_scope[] = {"scope"};
    memset(query, 0, sizeof(ReportQuery));
    if (lex_has(parsed, "id")) {
        StatusCode status = lex_reject_unknown(parsed, allowed_id, 1);
        if (status != ST_OK) {
            return status;
        }
        query->player_report = true;
        return lex_ident(lex_get(parsed, "id"), "id", ID_SIZE - 1, query->id);
    }
    StatusCode status = lex_require(parsed, required_scope, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_unknown(parsed, allowed_summary, 3);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(lex_get(parsed, "scope"), "summary") != 0) {
        return err_status(ST_BAD_ARG, "scope=%s", lex_get(parsed, "scope"));
    }
    if (lex_has(parsed, "sport")) {
        const char *sport = lex_get(parsed, "sport");
        if (!contains(SPORTS, 4, sport)) {
            return err_status(ST_BAD_ARG, "sport=%s", sport);
        }
        query->has_sport = true;
        snprintf(query->sport, sizeof(query->sport), "%s", sport);
    }
    if (lex_has(parsed, "min_games")) {
        status = lex_parse_int(lex_get(parsed, "min_games"), 0, 1000,
                               "min_games", &query->min_games);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

StatusCode srch_filter(const Registry *registry, bool has_sport, const char *sport,
                       int64_t min_games, PlayerList *list) {
    list->count = 0;
    for (int index = 0; index < registry->count; index++) {
        const Player *player = &registry->players[index];
        if (has_sport && strcmp(player->sport, sport) != 0) {
            continue;
        }
        if (player->games < min_games) {
            continue;
        }
        list->items[list->count] = player;
        list->count++;
    }
    return ST_OK;
}

static bool comes_before(const Player *left, const Player *right, const char *metric) {
    int64_t left_value = dom_metric(left, metric);
    int64_t right_value = dom_metric(right, metric);
    if (left_value != right_value) {
        return left_value > right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

void srch_rank(PlayerList *list, const char *metric, int64_t top) {
    for (int index = 1; index < list->count; index++) {
        const Player *key = list->items[index];
        int slot = index - 1;
        while (slot >= 0 && comes_before(key, list->items[slot], metric)) {
            list->items[slot + 1] = list->items[slot];
            slot--;
        }
        list->items[slot + 1] = key;
    }
    if (top < list->count) {
        list->count = (int)top;
    }
}
