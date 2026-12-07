#include "common.h"

typedef struct {
    int sort_score;
    const char *ex_id;
} FilterCandidate;

static int filter_candidate_cmp(const void *left, const void *right) {
    const FilterCandidate *a = (const FilterCandidate *)left;
    const FilterCandidate *b = (const FilterCandidate *)right;
    if (a->sort_score != b->sort_score) {
        return a->sort_score - b->sort_score;
    }
    return strcmp(a->ex_id, b->ex_id);
}

static int leaderboard_user_cmp(const void *left, const void *right) {
    const User *a = *(const User *const *)left;
    const User *b = *(const User *const *)right;
    if (a->total_load != b->total_load) {
        return a->total_load > b->total_load ? -1 : 1;
    }
    if (a->sessions != b->sessions) {
        return a->sessions > b->sessions ? -1 : 1;
    }
    return strcmp(a->uid, b->uid);
}

StatusCode srch_filter(const char *goal_token, const char *level_token,
                       const char *equip_token, Response *response) {
    char goal[4];
    StatusCode status = dom_validate_goal(goal_token, goal);
    if (status != ST_OK) {
        return status;
    }
    int64_t level_value = 0;
    status = lex_int(level_token, &level_value);
    if (status != ST_OK) {
        return status;
    }
    int level = 0;
    status = dom_validate_level(level_value, &level);
    if (status != ST_OK) {
        return status;
    }
    int64_t equip_value = 0;
    status = lex_int(equip_token, &equip_value);
    if (status != ST_OK) {
        return status;
    }
    int equipment = 0;
    status = dom_validate_equipment(equip_value, &equipment);
    if (status != ST_OK) {
        return status;
    }
    int catalog_size = 0;
    const Exercise *catalog = dom_catalog(&catalog_size);
    FilterCandidate matches[16];
    int match_count = 0;
    for (int index = 0; index < catalog_size; index++) {
        const Exercise *item = &catalog[index];
        if (!dom_supports_goal(item, goal)) {
            continue;
        }
        if ((item->equipment & equipment) != item->equipment) {
            continue;
        }
        if (item->intensity > level) {
            continue;
        }
        int score = item->intensity * 10 + (7 - dom_goal_rank(goal, item->muscle)) * 4;
        matches[match_count].sort_score = -score;
        matches[match_count].ex_id = item->ex_id;
        match_count++;
    }
    qsort(matches, (size_t)match_count, sizeof(FilterCandidate), filter_candidate_cmp);
    if (match_count == 0) {
        resp_add(response, "FILTER 0");
        return ST_OK;
    }
    char ids[128];
    snprintf(ids, sizeof(ids), "%s", matches[0].ex_id);
    for (int index = 1; index < match_count; index++) {
        size_t used = strlen(ids);
        snprintf(ids + used, sizeof(ids) - used, ",%s", matches[index].ex_id);
    }
    char line[MAX_LINE_BYTES];
    snprintf(line, sizeof(line), "FILTER %d %s", match_count, ids);
    resp_add(response, line);
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const char *count_token,
                            Response *response) {
    int64_t limit = 0;
    StatusCode status = lex_int(count_token, &limit);
    if (status != ST_OK) {
        return status;
    }
    if (limit < 1 || limit > 20) {
        return ST_DOMAIN;
    }
    if (reg_count(registry) == 0) {
        return ST_EMPTY;
    }
    const User *users[MAX_USERS];
    for (int index = 0; index < registry->count; index++) {
        users[index] = &registry->users[index];
    }
    qsort(users, (size_t)registry->count, sizeof(users[0]), leaderboard_user_cmp);
    int shown = registry->count;
    if (limit < shown) {
        shown = (int)limit;
    }
    char line[MAX_LINE_BYTES];
    snprintf(line, sizeof(line), "LEADERBOARD %d", shown);
    resp_add(response, line);
    for (int index = 0; index < shown; index++) {
        snprintf(line, sizeof(line), "RANK %d %s %" PRId64 " %" PRId64,
                 index + 1, users[index]->uid, users[index]->total_load,
                 users[index]->sessions);
        resp_add(response, line);
    }
    return ST_OK;
}
