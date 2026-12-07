#include "common.h"

static void engine_reset(Engine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
}

static void engine_dispose(Engine *engine) {
    reg_free(&engine->reg);
    jrn_free(&engine->jrn);
}

static StatusCode route(Engine *engine, const TokenVec *tv, Err *err) {
    char command[LEX_TOKEN_LEN];
    StatusCode rc = lex_command(tv->tokens[0], command, sizeof(command), err);
    if (rc != ST_OK) {
        return rc;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(engine, tv, err);
    }
    if (strcmp(command, "LOG") == 0) {
        return ops_log(engine, tv, err);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, tv, err);
    }
    if (strcmp(command, "FILTER") == 0) {
        char skill[NAME_LEN];
        int64_t min_minutes = 0;
        int64_t min_score = 0;
        rc = srch_decode_filter(tv, skill, sizeof(skill), &min_minutes, &min_score, err);
        if (rc != ST_OK) {
            return rc;
        }
        return srch_filter(&engine->reg, skill, min_minutes, min_score, err);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        int64_t k = 0;
        if ((rc = lex_require_arity(tv, 2, err)) != ST_OK) {
            return rc;
        }
        if ((rc = lex_int(tv->tokens[1], 1, 100, &k, err)) != ST_OK) {
            return rc;
        }
        return srch_leaderboard(&engine->reg, k, err);
    }
    if (strcmp(command, "REPORT") == 0) {
        char lang[NAME_LEN];
        if ((rc = lex_require_arity(tv, 2, err)) != ST_OK) {
            return rc;
        }
        if ((rc = lex_ident(tv->tokens[1], lang, sizeof(lang), err)) != ST_OK) {
            return rc;
        }
        return met_report(&engine->reg, lang, err);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps = 0;
        int64_t undone = 0;
        if ((rc = lex_require_arity(tv, 2, err)) != ST_OK) {
            return rc;
        }
        if ((rc = lex_int(tv->tokens[1], 0, 1000, &steps, err)) != ST_OK) {
            return rc;
        }
        rc = jrn_undo(&engine->jrn, &engine->reg, steps, &undone, err);
        if (rc != ST_OK) {
            return rc;
        }
        printf("OK rolled_back=%" PRId64 " journal=%d entities=%d\n",
               undone, jrn_size(&engine->jrn), reg_count(&engine->reg));
        return ST_OK;
    }
    err_set(err, "BAD_CMD");
    return ST_BAD_ARG;
}

int main(void) {
    Engine engine;
    engine_reset(&engine);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenVec tv;
        Err err;
        err.code[0] = '\0';
        StatusCode rc = lex_split(line, &tv, &err);
        if (rc != ST_OK) {
            err_print(&err);
            continue;
        }
        if (tv.count == 0) {
            continue;
        }
        char command[LEX_TOKEN_LEN];
        rc = lex_command(tv.tokens[0], command, sizeof(command), &err);
        if (rc != ST_OK) {
            err_print(&err);
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        rc = route(&engine, &tv, &err);
        if (rc != ST_OK) {
            err_print(&err);
        }
    }
    engine_dispose(&engine);
    return 0;
}
