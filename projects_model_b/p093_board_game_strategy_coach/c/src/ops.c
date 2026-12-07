#include "common.h"

static StatusCode reject(const char *code) {
    printf("ERR %s\n", code);
    return ST_BAD_ARG;
}

static StatusCode no_session(void) {
    return reject("NO_SESSION");
}

StatusCode ops_init(OperationEngine *engine, const Fields *fields) {
    static const char *const required[] = {"budget", "target"};
    int64_t budget = 0;
    int64_t target = 0;
    if (!lex_keys(fields, required, 2, NULL, 0)) return reject("BAD_ARG");
    if (!lex_int(lex_field(fields, "budget"), 100, 100000, &budget)) return reject("BAD_ARG");
    if (!lex_int(lex_field(fields, "target"), 1, 500, &target)) return reject("BAD_ARG");
    reg_clear(&engine->registry);
    jrn_clear(&engine->journal);
    engine->budget = budget;
    engine->target = target;
    engine->active = true;
    printf("OK INIT budget=%" PRId64 " target=%" PRId64 "\n", budget, target);
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, const Fields *fields) {
    static const char *const required[] = {"id", "role", "pos", "res"};
    static const char *const optional[] = {"goal"};
    int64_t role = 0, pos = 0, res = 0, goal = 0;
    Player player;
    if (!engine->active) return no_session();
    if (!lex_keys(fields, required, 4, optional, 1)) return reject("BAD_ARG");
    const char *goal_text = lex_field(fields, "goal");
    if (goal_text == NULL) goal_text = "0";
    if (!lex_int(lex_field(fields, "role"), 1, 4, &role)) return reject("BAD_ARG");
    if (!lex_int(lex_field(fields, "pos"), 0, 23, &pos)) return reject("BAD_ARG");
    if (!lex_int(lex_field(fields, "res"), 0, 1000, &res)) return reject("BAD_ARG");
    if (!lex_int(goal_text, 0, 100, &goal)) return reject("BAD_ARG");
    if (!dom_make(lex_field(fields, "id"), (int)role, (int)pos, (int)res, (int)goal, &player)) {
        return reject("BAD_ARG");
    }
    if (reg_get(&engine->registry, player.id) != NULL) return reject("EXISTS");
    if (reg_count(&engine->registry) >= MAX_PLAYERS) return reject("CAPACITY");
    if (reg_total_resources(&engine->registry) + player.res > engine->budget) {
        return reject("BUDGET");
    }
    reg_add(&engine->registry, &player);
    jrn_log(&engine->journal, JRN_REGISTER, NULL, &player);
    printf("OK REGISTER id=%s score=%" PRId64 " status=%s\n", player.id,
           dom_score(&player, engine->target), dom_status(&player, engine->target));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Fields *fields) {
    static const char *const required[] = {"id"};
    static const char *const optional[] = {"pos", "res", "goal"};
    int64_t value = 0;
    Player previous, candidate;
    if (!engine->active) return no_session();
    if (!lex_keys(fields, required, 1, optional, 3)) return reject("BAD_ARG");
    const Player *found = reg_get(&engine->registry, lex_field(fields, "id"));
    if (found == NULL) return reject("NOT_FOUND");
    if (fields->count == 1) return reject("BAD_ARG");
    previous = *found;
    int pos = previous.pos;
    int res = previous.res;
    int goal = previous.goal;
    const char *text = lex_field(fields, "pos");
    if (text != NULL) {
        if (!lex_int(text, 0, 23, &value)) return reject("BAD_ARG");
        pos = (int)value;
    }
    text = lex_field(fields, "res");
    if (text != NULL) {
        if (!lex_int(text, 0, 1000, &value)) return reject("BAD_ARG");
        res = (int)value;
    }
    text = lex_field(fields, "goal");
    if (text != NULL) {
        if (!lex_int(text, 0, 100, &value)) return reject("BAD_ARG");
        goal = (int)value;
    }
    dom_changed(&previous, pos, res, goal, &candidate);
    if (reg_total_resources(&engine->registry) + candidate.res - previous.res > engine->budget) {
        return reject("BUDGET");
    }
    reg_put(&engine->registry, &candidate);
    jrn_log(&engine->journal, JRN_UPDATE, &previous, &candidate);
    printf("OK UPDATE id=%s score=%" PRId64 " status=%s\n", candidate.id,
           dom_score(&candidate, engine->target), dom_status(&candidate, engine->target));
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Fields *fields) {
    static const char *const required[] = {"id"};
    Player saved;
    if (!engine->active) return no_session();
    if (!lex_keys(fields, required, 1, NULL, 0)) return reject("BAD_ARG");
    const Player *found = reg_get(&engine->registry, lex_field(fields, "id"));
    if (found == NULL) return reject("NOT_FOUND");
    saved = *found;
    reg_remove(&engine->registry, saved.id);
    jrn_log(&engine->journal, JRN_REMOVE, &saved, NULL);
    printf("OK REMOVE id=%s remaining=%d\n", saved.id, reg_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_evaluate(OperationEngine *engine, const Fields *fields) {
    static const char *const required[] = {"id"};
    if (!engine->active) return no_session();
    if (!lex_keys(fields, required, 1, NULL, 0)) return reject("BAD_ARG");
    const Player *player = reg_get(&engine->registry, lex_field(fields, "id"));
    if (player == NULL) return reject("NOT_FOUND");
    Advice advice = dom_advise(player, engine->target);
    printf("EVAL id=%s score=%" PRId64 " status=%s action=%s reason=%s\n", player->id,
           dom_score(player, engine->target), dom_status(player, engine->target),
           advice.action, advice.reason);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Fields *fields) {
    static const char *const required[] = {"steps"};
    int64_t steps = 0;
    if (!engine->active) return no_session();
    if (!lex_keys(fields, required, 1, NULL, 0)) return reject("BAD_ARG");
    if (!lex_int(lex_field(fields, "steps"), 1, 100, &steps)) return reject("BAD_ARG");
    int restored = jrn_rollback(&engine->journal, &engine->registry, (int)steps);
    if (restored == 0) return reject("JOURNAL_EMPTY");
    printf("OK ROLLBACK steps=%" PRId64 " restored=%d count=%d\n", steps, restored,
           reg_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_leaderboard(OperationEngine *engine, const Fields *fields) {
    static const char *const required[] = {"k"};
    static const char *const optional[] = {"role", "min_score"};
    int64_t limit = 0, minimum = 0;
    int role = -1;
    BoardResult board;
    if (!engine->active) return no_session();
    if (!lex_keys(fields, required, 1, optional, 2)) return reject("BAD_ARG");
    if (!lex_int(lex_field(fields, "k"), 1, 20, &limit)) return reject("BAD_ARG");
    const char *text = lex_field(fields, "role");
    if (text != NULL) {
        int64_t value = 0;
        if (!lex_int(text, 1, 4, &value)) return reject("BAD_ARG");
        role = (int)value;
    }
    text = lex_field(fields, "min_score");
    if (text != NULL) {
        if (!lex_int(text, 0, 9999, &minimum)) return reject("BAD_ARG");
    }
    srch_top_k(&engine->registry, engine->target, (int)limit, role, minimum, &board);
    Summary summary = met_summarize(&board, reg_total_resources(&engine->registry),
                                    engine->budget);
    met_print_header(board.total, board.shown, &summary);
    met_print_rows(&board, engine->target);
    return ST_OK;
}

