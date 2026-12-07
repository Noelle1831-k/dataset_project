#include "common.h"

static StatusCode ops_guard(const Engine *engine) {
    return engine->state.initialized ? ST_OK : ST_NO_INIT;
}

static bool ops_integer(const Command *command, const char *key, int64_t *value) {
    return lex_int(cmd_get(command, key), value);
}

StatusCode ops_init(Engine *engine, const Command *command, Output *output) {
    static const char *const allowed[] = {"budget", "wage_cap"};
    static const char *const required[] = {"budget", "wage_cap"};
    if (!lex_only(command, allowed, 2) || !lex_require(command, required, 2)) {
        return ST_BAD_ARG;
    }
    int64_t budget = 0;
    int64_t cap = 0;
    if (!ops_integer(command, "budget", &budget) ||
        !ops_integer(command, "wage_cap", &cap) ||
        !dom_in_range(budget, 0, 1000000) || !dom_in_range(cap, 1, 100000)) {
        return ST_BAD_ARG;
    }
    dom_reset_state(&engine->state, budget, cap);
    jrn_clear(&engine->journal);
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line), "OK INIT budget=%" PRId64 " wage_cap=%" PRId64,
             budget, cap);
    io_add(output, line);
    return ST_OK;
}

StatusCode ops_sign(Engine *engine, const Command *command, Output *output) {
    static const char *const allowed[] = {"id", "role", "rating", "wage", "form"};
    static const char *const required[] = {"id", "role", "rating", "wage"};
    static const char *const roles[] = {"GK", "DEF", "MID", "FWD"};
    const StatusCode guard = ops_guard(engine);
    if (guard != ST_OK) {
        return guard;
    }
    if (!lex_only(command, allowed, 5) || !lex_require(command, required, 4)) {
        return ST_BAD_ARG;
    }
    const char *id = cmd_get(command, "id");
    if (id == NULL || !lex_valid_id(id)) {
        return ST_BAD_ARG;
    }
    char role[TM_ROLE_CAP];
    const char *role_text = cmd_get(command, "role");
    if (role_text == NULL ||
        !dom_choice(role_text, roles, 4, role, sizeof(role))) {
        return ST_BAD_ARG;
    }
    int64_t rating = 0;
    int64_t wage = 0;
    int64_t form = 0;
    const char *form_text = cmd_get(command, "form");
    if (!ops_integer(command, "rating", &rating) ||
        !ops_integer(command, "wage", &wage) ||
        !lex_int(form_text == NULL ? "50" : form_text, &form) ||
        !dom_in_range(rating, 0, 100) || !dom_in_range(wage, 1, 10000) ||
        !dom_in_range(form, 0, 100)) {
        return ST_BAD_ARG;
    }
    if (reg_has(&engine->state.registry, id)) {
        return ST_DUP_ID;
    }
    if (reg_total_wage(&engine->state.registry) + wage >
        engine->state.wage_cap) {
        return ST_WAGE_CAP;
    }
    const int64_t fee = wage * 2 + rating * 10;
    if (fee > engine->state.budget) {
        return ST_BUDGET;
    }
    if (!jrn_record(&engine->journal, "SIGN", &engine->state)) {
        return ST_NO_HISTORY;
    }
    engine->state.budget -= fee;
    Player player;
    dom_make_player(&player, id, role, rating, wage, form);
    reg_add(&engine->state.registry, &player);
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line),
             "OK SIGN id=%s role=%s rating=%" PRId64 " form=%" PRId64
             " wage=%" PRId64 " fee=%" PRId64 " budget=%" PRId64,
             id, role, rating, form, wage, fee, engine->state.budget);
    io_add(output, line);
    return ST_OK;
}

StatusCode ops_train(Engine *engine, const Command *command, Output *output) {
    static const char *const allowed[] = {"id", "points"};
    static const char *const required[] = {"id", "points"};
    const StatusCode guard = ops_guard(engine);
    if (guard != ST_OK) {
        return guard;
    }
    if (!lex_only(command, allowed, 2) || !lex_require(command, required, 2)) {
        return ST_BAD_ARG;
    }
    const char *id = cmd_get(command, "id");
    Player *player = reg_get(&engine->state.registry, id);
    if (player == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t points = 0;
    if (!ops_integer(command, "points", &points) ||
        !dom_in_range(points, 1, 10)) {
        return ST_BAD_ARG;
    }
    const int64_t cost = points * 75;
    if (cost > engine->state.budget) {
        return ST_BUDGET;
    }
    if (!jrn_record(&engine->journal, "TRAIN", &engine->state)) {
        return ST_NO_HISTORY;
    }
    engine->state.budget -= cost;
    player->rating = player->rating + points > 100
        ? 100 : player->rating + points;
    player->form = player->form + points * 2 > 100
        ? 100 : player->form + points * 2;
    player->trainings += 1;
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line),
             "OK TRAIN id=%s points=%" PRId64 " rating=%" PRId64
             " form=%" PRId64 " cost=%" PRId64 " budget=%" PRId64,
             id, points, player->rating, player->form, cost, engine->state.budget);
    io_add(output, line);
    return ST_OK;
}

StatusCode ops_match(Engine *engine, const Command *command, Output *output) {
    static const char *const allowed[] = {"opponent", "tactic"};
    static const char *const required[] = {"opponent", "tactic"};
    static const char *const tactics[] = {"ATTACK", "BALANCED", "DEFEND"};
    const StatusCode guard = ops_guard(engine);
    if (guard != ST_OK) {
        return guard;
    }
    if (!lex_only(command, allowed, 2) || !lex_require(command, required, 2)) {
        return ST_BAD_ARG;
    }
    int64_t opponent = 0;
    const char *tactic_text = cmd_get(command, "tactic");
    char tactic[TM_ROLE_CAP + 4];
    if (!ops_integer(command, "opponent", &opponent) ||
        !dom_in_range(opponent, 0, 100) || tactic_text == NULL ||
        !dom_choice(tactic_text, tactics, 3, tactic, sizeof(tactic))) {
        return ST_BAD_ARG;
    }
    if (reg_size(&engine->state.registry) < 3) {
        return ST_EMPTY;
    }
    int64_t total_rating = 0;
    int64_t total_form = 0;
    for (int index = 0; index < engine->state.registry.count; ++index) {
        total_rating += engine->state.registry.players[index].rating;
        total_form += engine->state.registry.players[index].form;
    }
    const int64_t count = reg_size(&engine->state.registry);
    const int64_t power = (2 * total_rating + total_form) / (3 * count);
    int64_t adjustment = 0;
    if (strcmp(tactic, "ATTACK") == 0) {
        adjustment = 6;
    } else if (strcmp(tactic, "DEFEND") == 0) {
        adjustment = -5;
    }
    const int64_t effective = power + adjustment > 0 ? power + adjustment : 0;
    const int64_t margin = effective - opponent;
    int64_t reward = 0;
    int64_t points = 0;
    const char *result = dom_match_outcome(margin, &reward, &points);
    if (!jrn_record(&engine->journal, "MATCH", &engine->state)) {
        return ST_NO_HISTORY;
    }
    engine->state.tick += 1;
    engine->state.budget += reward;
    engine->state.points += points;
    if (strcmp(result, "WIN") == 0) {
        engine->state.wins += 1;
    } else if (strcmp(result, "DRAW") == 0) {
        engine->state.draws += 1;
    } else {
        engine->state.losses += 1;
    }
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line),
             "OK MATCH tick=%" PRId64 " result=%s power=%" PRId64
             " effective=%" PRId64 " margin=%" PRId64 " tactic=%s"
             " reward=%" PRId64 " points=%" PRId64 " budget=%" PRId64,
             engine->state.tick, result, power, effective, margin, tactic,
             reward, engine->state.points, engine->state.budget);
    io_add(output, line);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Command *command, Output *output) {
    static const char *const allowed[] = {"steps"};
    static const char *const required[] = {"steps"};
    const StatusCode guard = ops_guard(engine);
    if (guard != ST_OK) {
        return guard;
    }
    if (!lex_only(command, allowed, 1) || !lex_require(command, required, 1)) {
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    if (!ops_integer(command, "steps", &steps) ||
        !dom_in_range(steps, 1, 1000)) {
        return ST_BAD_ARG;
    }
    GameState restored;
    if (jrn_rewind(&engine->journal, steps, &restored) != ST_OK) {
        return ST_NO_HISTORY;
    }
    engine->state = restored;
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line),
             "OK ROLLBACK steps=%" PRId64 " tick=%" PRId64
             " budget=%" PRId64 " players=%d points=%" PRId64,
             steps, engine->state.tick, engine->state.budget,
             reg_size(&engine->state.registry), engine->state.points);
    io_add(output, line);
    return ST_OK;
}
