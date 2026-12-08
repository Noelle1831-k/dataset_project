#include "common.h"

static const char *const SRCH_FILTER_KEYS[] = {
    "team", "role", "min_skill", "sort", "order", "limit"
};
static const char *const SRCH_LEADER_KEYS[] = {"metric", "order", "limit"};
static const char *const SRCH_ROLES[] = {"guard", "wing", "post"};
static const char *const SRCH_SORTS[] = {"skill", "stamina", "salary", "id"};
static const char *const SRCH_ORDERS[] = {"asc", "desc"};
static const char *const SRCH_METRICS[] = {"rating", "wins", "budget", "roster"};

static int srch_athlete_compare(const Athlete *left, const Athlete *right,
                                const char *sort_key, const char *order) {
    int primary = 0;
    if (strcmp(sort_key, "id") == 0) {
        primary = strcmp(left->id, right->id);
    } else {
        int64_t a = left->skill;
        int64_t b = right->skill;
        if (strcmp(sort_key, "stamina") == 0) {
            a = left->stamina;
            b = right->stamina;
        } else if (strcmp(sort_key, "salary") == 0) {
            a = left->salary;
            b = right->salary;
        }
        primary = a < b ? -1 : a > b ? 1 : 0;
    }
    if (strcmp(order, "desc") == 0) {
        primary = -primary;
    }
    if (primary != 0) {
        return primary;
    }
    return strcmp(left->id, right->id);
}

static void srch_sort_athletes(Athlete *items[], int count,
                               const char *sort_key, const char *order) {
    for (int index = 1; index < count; ++index) {
        Athlete *current = items[index];
        int position = index - 1;
        while (position >= 0 &&
               srch_athlete_compare(items[position], current, sort_key, order) > 0) {
            items[position + 1] = items[position];
            position -= 1;
        }
        items[position + 1] = current;
    }
}

StatusCode srch_filter(Registry *registry, const CommandLine *command) {
    StatusCode status = lex_ensure_keys(command, SRCH_FILTER_KEYS, 6);
    const char *team_id = NULL;
    const char *role = NULL;
    const char *sort_key = NULL;
    const char *order = NULL;
    int64_t min_skill = 0;
    int64_t limit = 0;
    if (status == ST_OK) {
        status = lex_decode_ident(command, "team", false, "", &team_id);
    }
    if (status == ST_OK) {
        status = lex_decode_choice(command, "role", SRCH_ROLES, 3, false, "", &role);
    }
    if (status == ST_OK) {
        status = lex_decode_int(command, "min_skill", false, 0, 0, 100, &min_skill);
    }
    if (status == ST_OK) {
        status = lex_decode_choice(command, "sort", SRCH_SORTS, 4, false,
                                   "skill", &sort_key);
    }
    if (status == ST_OK) {
        status = lex_decode_choice(command, "order", SRCH_ORDERS, 2, false,
                                   "desc", &order);
    }
    if (status == ST_OK) {
        status = lex_decode_int(command, "limit", false, 10, 1, 100, &limit);
    }
    if (status != ST_OK) {
        return status;
    }
    if (team_id[0] != '\0' && reg_team(registry, team_id) == NULL) {
        return ST_NOT_FOUND;
    }
    Athlete *items[TB_MAX_ATHLETES];
    int count = reg_collect_athletes(registry, items, TB_MAX_ATHLETES);
    int matches = 0;
    for (int index = 0; index < count; ++index) {
        Athlete *athlete = items[index];
        if (team_id[0] != '\0' && strcmp(athlete->team, team_id) != 0) {
            continue;
        }
        if (role[0] != '\0' && strcmp(athlete->role, role) != 0) {
            continue;
        }
        if (athlete->skill < min_skill) {
            continue;
        }
        items[matches] = athlete;
        matches += 1;
    }
    srch_sort_athletes(items, matches, sort_key, order);
    if ((int64_t)matches > limit) {
        matches = (int)limit;
    }
    int64_t skills[TB_MAX_ATHLETES];
    for (int index = 0; index < matches; ++index) {
        skills[index] = items[index]->skill;
    }
    Stats stats = met_calculate(skills, matches);
    char line[512];
    met_filter_header(&stats, line, sizeof(line));
    puts(line);
    for (int index = 0; index < matches; ++index) {
        met_athlete_row(items[index], line, sizeof(line));
        puts(line);
    }
    return ST_OK;
}

static int64_t srch_metric_value(Registry *registry, const Team *team,
                                 const char *metric) {
    if (strcmp(metric, "rating") == 0) {
        Athlete roster[TB_MAX_ROSTER];
        int count = reg_roster(registry, team, roster, TB_MAX_ROSTER);
        return dom_team_rating(roster, count);
    }
    if (strcmp(metric, "wins") == 0) {
        return team->wins;
    }
    if (strcmp(metric, "budget") == 0) {
        return team->budget;
    }
    return team->roster_count;
}

static int srch_team_compare(Registry *registry, const Team *left, const Team *right,
                             const char *metric, const char *order) {
    int64_t a = srch_metric_value(registry, left, metric);
    int64_t b = srch_metric_value(registry, right, metric);
    int primary = a < b ? -1 : a > b ? 1 : 0;
    if (strcmp(order, "desc") == 0) {
        primary = -primary;
    }
    if (primary != 0) {
        return primary;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_leaderboard(Registry *registry, const CommandLine *command) {
    StatusCode status = lex_ensure_keys(command, SRCH_LEADER_KEYS, 3);
    const char *metric = NULL;
    const char *order = NULL;
    int64_t limit = 0;
    if (status == ST_OK) {
        status = lex_decode_choice(command, "metric", SRCH_METRICS, 4, true,
                                   NULL, &metric);
    }
    if (status == ST_OK) {
        status = lex_decode_choice(command, "order", SRCH_ORDERS, 2, false,
                                   "desc", &order);
    }
    if (status == ST_OK) {
        status = lex_decode_int(command, "limit", false, 10, 1, 100, &limit);
    }
    if (status != ST_OK) {
        return status;
    }
    Team *items[TB_MAX_TEAMS];
    int count = reg_collect_teams(registry, items, TB_MAX_TEAMS);
    for (int index = 1; index < count; ++index) {
        Team *current = items[index];
        int position = index - 1;
        while (position >= 0 &&
               srch_team_compare(registry, items[position], current, metric, order) > 0) {
            items[position + 1] = items[position];
            position -= 1;
        }
        items[position + 1] = current;
    }
    if ((int64_t)count > limit) {
        count = (int)limit;
    }
    char line[512];
    met_rank_header(metric, count, line, sizeof(line));
    puts(line);
    for (int index = 0; index < count; ++index) {
        int64_t value = srch_metric_value(registry, items[index], metric);
        met_rank_row(index + 1, items[index]->id, value, line, sizeof(line));
        puts(line);
    }
    return ST_OK;
}
