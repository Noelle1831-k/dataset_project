#include "common.h"

static const char *const FILTER_KEYS[] = {
    "team", "min_power", "max_power", "claimed"
};
static const char *const RANK_KEYS[] = {"k"};

void srch_filter(OperationEngine *engine, const Parsed *parsed,
                 Response *response)
{
    char team[TEAM_CAP];
    bool has_team = lex_has(parsed, "team");
    bool has_claimed = lex_has(parsed, "claimed");
    int64_t low = 0, high = 10000, claimed = 0;
    Unit ordered[MAX_UNITS];
    size_t count;
    size_t index;
    size_t matched = 0;

    if (!engine->world.ready) {
        res_error(response, "INIT");
        return;
    }
    if (lex_check_allowed(parsed, FILTER_KEYS, 4) != NULL) {
        res_error(response, "ARG");
        return;
    }
    if (has_team && !lex_parse_team(lex_get(parsed, "team"), team, sizeof(team))) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "min_power") &&
        !lex_parse_int(lex_get(parsed, "min_power"), 0, 10000, &low)) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "max_power") &&
        !lex_parse_int(lex_get(parsed, "max_power"), 0, 10000, &high)) {
        res_error(response, "ARG");
        return;
    }
    if (low > high) {
        res_error(response, "ARG");
        return;
    }
    if (has_claimed) {
        const char *text = lex_get(parsed, "claimed");
        if (strcmp(text, "0") == 0) {
            claimed = 0;
        } else if (strcmp(text, "1") == 0) {
            claimed = 1;
        } else {
            res_error(response, "ARG");
            return;
        }
    }
    count = reg_ordered(&engine->registry, ordered);
    for (index = 0; index < count; ++index) {
        const Unit *unit = &ordered[index];
        if (has_team && strcmp(unit->team, team) != 0) {
            continue;
        }
        if (unit->power < low || unit->power > high) {
            continue;
        }
        if (has_claimed && unit->claimed != claimed) {
            continue;
        }
        matched += 1;
    }
    res_add(response, "FILTER %zu", matched);
    for (index = 0; index < count; ++index) {
        const Unit *unit = &ordered[index];
        if (has_team && strcmp(unit->team, team) != 0) {
            continue;
        }
        if (unit->power < low || unit->power > high) {
            continue;
        }
        if (has_claimed && unit->claimed != claimed) {
            continue;
        }
        res_add(response, "MATCH %s %s %" PRId64 " %" PRId64 " %" PRId64
                " %" PRId64 " %" PRId64,
                unit->uid, unit->team, unit->r, unit->c, unit->power,
                unit->claimed, dom_score(unit, &engine->world));
    }
}

static bool rank_before(OperationEngine *engine, const Unit *left,
                        const Unit *right)
{
    int64_t left_score = dom_score(left, &engine->world);
    int64_t right_score = dom_score(right, &engine->world);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->power != right->power) {
        return left->power > right->power;
    }
    return strcmp(left->uid, right->uid) < 0;
}

void srch_rank(OperationEngine *engine, const Parsed *parsed, Response *response)
{
    Unit units[MAX_UNITS];
    size_t count;
    size_t index;
    int64_t k = 3;
    size_t take;

    if (!engine->world.ready) {
        res_error(response, "INIT");
        return;
    }
    if (lex_check_allowed(parsed, RANK_KEYS, 1) != NULL) {
        res_error(response, "ARG");
        return;
    }
    if (lex_has(parsed, "k") &&
        !lex_parse_int(lex_get(parsed, "k"), 1, 20, &k)) {
        res_error(response, "ARG");
        return;
    }
    count = reg_ordered(&engine->registry, units);
    for (index = 1; index < count; ++index) {
        Unit moving = units[index];
        size_t position = index;
        while (position > 0 && rank_before(engine, &moving, &units[position - 1])) {
            units[position] = units[position - 1];
            position -= 1;
        }
        units[position] = moving;
    }
    take = (size_t)k < count ? (size_t)k : count;
    res_add(response, "RANK %zu", take);
    for (index = 0; index < take; ++index) {
        const Unit *unit = &units[index];
        res_add(response, "RANK %zu %s %" PRId64 " %s",
                index + 1, unit->uid, dom_score(unit, &engine->world), unit->team);
    }
}
