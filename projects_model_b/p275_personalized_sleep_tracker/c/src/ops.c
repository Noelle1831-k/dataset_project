#include "common.h"

static void commit(Engine *engine) {
    engine->registry.version += 1;
    jrn_capture(&engine->journal, &engine->registry);
}

StatusCode ops_register(Engine *engine, const Parsed *parsed) {
    const char *required[] = {"user", "bed", "wake", "goal"};
    const char *allowed[] = {"user", "bed", "wake", "goal"};
    StatusCode status = lex_require(parsed, required, 4, allowed, 4);
    if (status != ST_OK) return status;
    char uid[17];
    int bed, wake;
    int64_t goal;
    status = lex_user(lex_pair(parsed, "user")->value, uid);
    if (status != ST_OK) return status;
    if (reg_find(&engine->registry, uid) != NULL) return ST_EXISTS;
    status = dom_hhmm(lex_pair(parsed, "bed")->value, &bed);
    if (status != ST_OK) return status;
    status = dom_hhmm(lex_pair(parsed, "wake")->value, &wake);
    if (status != ST_OK) return status;
    status = lex_range(lex_pair(parsed, "goal")->value, MIN_GOAL, MAX_GOAL, &goal);
    if (status != ST_OK) return status;
    User user = dom_user(uid, bed, wake, (int)goal);
    if (!reg_add(&engine->registry, &user)) return ST_BAD_ARG;
    commit(engine);
    printf("OK REGISTER user=%s\n", uid);
    return ST_OK;
}

StatusCode ops_log(Engine *engine, const Parsed *parsed) {
    const char *required[] = {"user", "date", "quality", "caffeine", "exercise"};
    StatusCode status = lex_require(parsed, required, 5, required, 5);
    if (status != ST_OK) return status;
    char uid[17];
    status = lex_user(lex_pair(parsed, "user")->value, uid);
    if (status != ST_OK) return status;
    User *user = reg_find(&engine->registry, uid);
    if (user == NULL) return ST_NOT_FOUND;
    int date;
    int64_t quality, caffeine, exercise;
    status = dom_date(lex_pair(parsed, "date")->value, &date);
    if (status == ST_OK) status = lex_range(lex_pair(parsed, "quality")->value, 0, 100, &quality);
    if (status == ST_OK) status = lex_range(lex_pair(parsed, "caffeine")->value, 0, 10, &caffeine);
    if (status == ST_OK) status = lex_range(lex_pair(parsed, "exercise")->value, 0, 10, &exercise);
    if (status != ST_OK) return status;
    Log entry = dom_log(uid, date, (int)quality, (int)caffeine, (int)exercise);
    reg_log(&engine->registry, &entry);
    commit(engine);
    printf("OK LOG user=%s quality=%d score=%d\n", uid, (int)quality, dom_score(user));
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const Parsed *parsed) {
    const char *required[] = {"user"};
    const char *allowed[] = {"user", "bed", "wake", "goal"};
    StatusCode status = lex_require(parsed, required, 1, allowed, 4);
    if (status != ST_OK) return status;
    char uid[17];
    status = lex_user(lex_pair(parsed, "user")->value, uid);
    if (status != ST_OK) return status;
    const char *names[] = {"bed", "wake", "goal"};
    const Pair *field = NULL;
    int count = 0;
    for (int i = 0; i < 3; ++i) {
        Pair *candidate = lex_pair(parsed, names[i]);
        if (candidate != NULL) { field = candidate; count += 1; }
    }
    if (count != 1) return ST_SYNTAX;
    User *user = reg_find(&engine->registry, uid);
    if (user == NULL) return ST_NOT_FOUND;
    char shown[80];
    if (strcmp(field->key, "goal") == 0) {
        int64_t value;
        status = lex_range(field->value, MIN_GOAL, MAX_GOAL, &value);
        if (status != ST_OK) return status;
        user->goal = (int)value;
        snprintf(shown, sizeof(shown), "%d", (int)value);
    } else {
        int value;
        status = dom_hhmm(field->value, &value);
        if (status != ST_OK) return status;
        if (strcmp(field->key, "bed") == 0) user->bed = value; else user->wake = value;
        dom_hhmm_text(value, shown);
    }
    commit(engine);
    printf("OK UPDATE user=%s %s=%s\n", uid, field->key, shown);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Parsed *parsed) {
    const char *required[] = {"user"};
    const char *allowed[] = {"user"};
    StatusCode status = lex_require(parsed, required, 1, allowed, 1);
    if (status != ST_OK) return status;
    char uid[17];
    status = lex_user(lex_pair(parsed, "user")->value, uid);
    if (status != ST_OK) return status;
    if (!reg_remove(&engine->registry, uid)) return ST_NOT_FOUND;
    commit(engine);
    printf("OK REMOVE user=%s\n", uid);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Parsed *parsed) {
    const char *required[] = {"steps"};
    StatusCode status = lex_require(parsed, required, 1, required, 1);
    if (status != ST_OK) return status;
    int64_t steps;
    status = lex_int(lex_pair(parsed, "steps")->value, &steps);
    if (status != ST_OK) return status;
    if (steps < 1) return ST_ROLLBACK;
    int version = 0;
    status = jrn_rollback(&engine->journal, &engine->registry, steps, &version);
    if (status != ST_OK) return status;
    printf("OK ROLLBACK version=%d\n", version);
    return ST_OK;
}
