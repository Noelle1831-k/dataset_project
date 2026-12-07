#include "common.h"

StatusCode ops_sign(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out)
{
    Athlete athlete;
    StatusCode status = dom_build(tokens, count, &athlete);
    if (status != ST_OK) {
        return status;
    }
    if (reg_has(&engine->registry, athlete.ident)) {
        return ST_DUPLICATE;
    }
    if (athlete.salary > engine->registry.budget) {
        return ST_FUNDS;
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ST_EMPTY;
    }
    engine->registry.budget -= athlete.salary;
    status = reg_add(&engine->registry, &athlete);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, OUT_SIZE,
             "OK SIGN id=%s sport=%s rating=%" PRId64 " budget=%" PRId64,
             athlete.ident, athlete.sport, athlete.rating, engine->registry.budget);
    return ST_OK;
}

StatusCode ops_train(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out)
{
    if (count != 2) {
        return ST_BAD_SYNTAX;
    }
    char ident[MAX_TOKEN];
    StatusCode status = lex_parse_word(tokens[0], 1, 12, ident);
    if (status != ST_OK) {
        return status;
    }
    int64_t delta = 0;
    status = lex_parse_int(tokens[1], 1, 10, &delta);
    if (status != ST_OK) {
        return status;
    }
    Athlete *athlete = reg_get(&engine->registry, ident);
    if (athlete == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t cost = delta * 500;
    if (cost > engine->registry.budget) {
        return ST_FUNDS;
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ST_EMPTY;
    }
    engine->registry.budget -= cost;
    int64_t rating = dom_train(athlete, delta);
    snprintf(out, OUT_SIZE,
             "OK TRAIN id=%s rating=%" PRId64 " sessions=%" PRId64 " budget=%" PRId64,
             ident, rating, athlete->sessions, engine->registry.budget);
    return ST_OK;
}

StatusCode ops_trade(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out)
{
    if (count != 2) {
        return ST_BAD_SYNTAX;
    }
    char ident[MAX_TOKEN];
    StatusCode status = lex_parse_word(tokens[0], 1, 12, ident);
    if (status != ST_OK) {
        return status;
    }
    int64_t price = 0;
    status = lex_parse_int(tokens[1], 0, 100000, &price);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has(&engine->registry, ident)) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ST_EMPTY;
    }
    reg_remove(&engine->registry, ident);
    engine->registry.budget += price;
    snprintf(out, OUT_SIZE,
             "OK TRADE id=%s price=%" PRId64 " roster=%d budget=%" PRId64,
             ident, price, reg_count(&engine->registry), engine->registry.budget);
    return ST_OK;
}

StatusCode ops_match(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out)
{
    if (count != 2) {
        return ST_BAD_SYNTAX;
    }
    StatusCode status = lex_require_sport(tokens[0]);
    if (status != ST_OK) {
        return status;
    }
    int64_t opponent = 0;
    status = lex_parse_int(tokens[1], 0, 150, &opponent);
    if (status != ST_OK) {
        return status;
    }
    Athlete roster[MAX_PLAYERS];
    int players = srch_filter_sport(engine->registry.players, engine->registry.count,
                                    tokens[0], roster);
    if (players == 0) {
        return ST_NO_ROSTER;
    }
    int64_t rating_total = 0;
    int64_t sessions = 0;
    for (int index = 0; index < players; index++) {
        rating_total += roster[index].rating;
        sessions += roster[index].sessions;
    }
    int64_t depth_bonus = players * 2;
    if (depth_bonus > 8) {
        depth_bonus = 8;
    }
    int64_t session_bonus = sessions > 12 ? 12 : sessions;
    int64_t power = rating_total / players + session_bonus + depth_bonus;
    const char *outcome = "LOSS";
    int64_t change = -2000;
    if (power > opponent) {
        outcome = "WIN";
        change = 5000;
    } else if (power == opponent) {
        outcome = "DRAW";
        change = 1000;
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ST_EMPTY;
    }
    engine->registry.budget += change;
    if (engine->registry.budget < 0) {
        engine->registry.budget = 0;
    }
    snprintf(out, OUT_SIZE,
             "MATCH %s power=%" PRId64 " opp=%" PRId64 " budget=%" PRId64,
             outcome, power, opponent, engine->registry.budget);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out)
{
    if (count != 1) {
        return ST_BAD_SYNTAX;
    }
    int64_t actions = 0;
    StatusCode status = lex_parse_int(tokens[0], 1, 99, &actions);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(&engine->journal, &engine->registry, actions);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, OUT_SIZE,
             "OK ROLLBACK n=%" PRId64 " roster=%d budget=%" PRId64,
             actions, reg_count(&engine->registry), engine->registry.budget);
    return ST_OK;
}

StatusCode ops_report(Engine *engine, char tokens[][MAX_TOKEN], int count, char *out)
{
    if (count > 2) {
        return ST_BAD_SYNTAX;
    }
    int filtered = 0;
    char scope[16] = "all";
    if (count >= 1) {
        StatusCode status = lex_require_sport(tokens[0]);
        if (status != ST_OK) {
            return status;
        }
        snprintf(scope, sizeof(scope), "%s", tokens[0]);
        filtered = 1;
    }
    int64_t top = 3;
    if (count == 2) {
        StatusCode status = lex_parse_int(tokens[1], 1, 10, &top);
        if (status != ST_OK) {
            return status;
        }
    }
    Athlete players[MAX_PLAYERS];
    Athlete filtered_players[MAX_PLAYERS];
    const Athlete *view = players;
    int player_count = reg_all(&engine->registry, players);
    if (filtered) {
        player_count = srch_filter_sport(players, player_count, scope, filtered_players);
        view = filtered_players;
    }
    Athlete ranked[10];
    int ranked_count = srch_rank_top(view, player_count, (size_t)top, ranked);
    met_render(view, player_count, ranked, ranked_count,
               engine->registry.budget, scope, out);
    return ST_OK;
}

StatusCode ops_dispatch(Engine *engine, const char *command,
                        char tokens[][MAX_TOKEN], int count, char *out)
{
    if (strcmp(command, "SIGN") == 0) return ops_sign(engine, tokens, count, out);
    if (strcmp(command, "TRAIN") == 0) return ops_train(engine, tokens, count, out);
    if (strcmp(command, "TRADE") == 0) return ops_trade(engine, tokens, count, out);
    if (strcmp(command, "MATCH") == 0) return ops_match(engine, tokens, count, out);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, tokens, count, out);
    if (strcmp(command, "REPORT") == 0) return ops_report(engine, tokens, count, out);
    return ST_UNKNOWN;
}
