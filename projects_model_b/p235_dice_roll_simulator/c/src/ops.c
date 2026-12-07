#include "common.h"

static const char *INIT_KEYS[] = {"sides", "count", "seed", "threshold"};
static const char *ROLL_KEYS[] = {"n"};
static const char *EVAL_KEYS[] = {"id"};

static void emit_alerts(Engine *engine, const Roll *roll) {
    if (engine->cfg.threshold <= 0 || roll->sum < engine->cfg.threshold) {
        engine->streak = 0;
        return;
    }
    engine->streak += 1;
    printf("ALERT ID=%" PRId64 " SUM=%" PRId64 "\n", roll->id, roll->sum);
    if (engine->streak == 3) {
        printf("ALERT STREAK=3\n");
    }
}

StatusCode ops_init(Engine *engine, const Command *cmd) {
    Config cfg = {6, 2, 1, 0};
    bool present = false;
    int64_t value = 0;
    StatusCode status = lex_check_keys(cmd, INIT_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_get_int(cmd, "sides", 2, 100, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    if (present) {
        cfg.sides = value;
    }
    status = lex_get_int(cmd, "count", 1, 10, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    if (present) {
        cfg.count = value;
    }
    status = lex_get_int(cmd, "seed", 0, 2147483646, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    if (present) {
        cfg.seed = value;
    }
    status = lex_get_int(cmd, "threshold", 0, 2000, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    if (present) {
        cfg.threshold = value;
    }
    engine->cfg = cfg;
    engine->rng = cfg.seed > 0 ? cfg.seed : 1;
    engine->streak = 0;
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->ready = true;
    printf("OK INIT SIDES=%" PRId64 " COUNT=%" PRId64 " SEED=%" PRId64 " THRESH=%" PRId64 "\n",
           cfg.sides, cfg.count, cfg.seed, cfg.threshold);
    return ST_OK;
}

StatusCode ops_roll(Engine *engine, const Command *cmd) {
    bool present = false;
    int64_t value = 0;
    int64_t repeats = 0;
    StatusCode status = ST_OK;
    if (!engine->ready) {
        return ST_STATE;
    }
    status = lex_check_keys(cmd, ROLL_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_get_int(cmd, "n", 1, 50, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    repeats = present ? value : 1;
    if ((int64_t)reg_size(&engine->registry) + repeats > MAX_ROLLS) {
        return ST_RANGE;
    }
    for (int64_t r = 0; r < repeats; r++) {
        int64_t faces[MAX_DICE];
        Roll *record = NULL;
        for (int64_t d = 0; d < engine->cfg.count; d++) {
            Step step = dom_advance(engine->rng, engine->cfg.sides);
            engine->rng = step.state;
            faces[d] = step.face;
        }
        record = reg_insert(&engine->registry, faces, (int)engine->cfg.count);
        if (record == NULL) {
            return ST_RANGE;
        }
        jrn_record(&engine->journal, record);
        printf("ROLL ID=%" PRId64 " D=", record->id);
        for (int i = 0; i < record->n; i++) {
            if (i > 0) {
                printf(",");
            }
            printf("%" PRId64, record->dice[i]);
        }
        printf(" SUM=%" PRId64 " SCORE=%" PRId64 "\n", record->sum, record->score);
        emit_alerts(engine, record);
    }
    return ST_OK;
}

StatusCode ops_eval(Engine *engine, const Command *cmd) {
    bool present = false;
    int64_t value = 0;
    int64_t id = 0;
    Roll *record = NULL;
    StatusCode status = ST_OK;
    if (!engine->ready) {
        return ST_STATE;
    }
    if (reg_size(&engine->registry) == 0) {
        return ST_EMPTY;
    }
    status = lex_check_keys(cmd, EVAL_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_get_int(cmd, "id", 1, 2147483646, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    id = present ? value : jrn_last_id(&engine->journal);
    record = reg_get(&engine->registry, id);
    if (record == NULL) {
        return ST_NOT_FOUND;
    }
    printf("EVAL ID=%" PRId64 " SUM=%" PRId64 " MIN=%" PRId64 " MAX=%" PRId64
           " DISTINCT=%" PRId64 " STRAIGHT=%" PRId64 " UNIFORM=%" PRId64 " SCORE=%" PRId64 "\n",
           record->id, record->sum, record->minv, record->maxv, record->distinct,
           record->straight, record->uniform, record->score);
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, const Command *cmd) {
    bool present = false;
    int64_t value = 0;
    int64_t amount = 0;
    StatusCode status = ST_OK;
    if (!engine->ready) {
        return ST_STATE;
    }
    status = lex_check_keys(cmd, ROLL_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_get_int(cmd, "n", 1, 50, &present, &value);
    if (status != ST_OK) {
        return status;
    }
    amount = present ? value : 1;
    if (amount > (int64_t)jrn_depth(&engine->journal)) {
        return ST_EMPTY;
    }
    jrn_rollback(&engine->journal, (int)amount, &engine->registry);
    engine->streak = 0;
    printf("UNDO N=%" PRId64 " LEFT=%d\n", amount, reg_size(&engine->registry));
    return ST_OK;
}
