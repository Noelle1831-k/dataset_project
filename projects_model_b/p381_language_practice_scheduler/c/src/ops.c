#include "common.h"

StatusCode ops_register(Engine *engine, const TokenVec *tv, Err *err) {
    StatusCode rc = lex_require_arity(tv, 6, err);
    if (rc != ST_OK) {
        return rc;
    }
    int64_t sid = 0;
    int64_t minutes = 0;
    int64_t difficulty = 0;
    char lang[NAME_LEN];
    char skill[NAME_LEN];
    if ((rc = lex_int(tv->tokens[1], 1, 999999, &sid, err)) != ST_OK) {
        return rc;
    }
    if ((rc = lex_ident(tv->tokens[2], lang, sizeof(lang), err)) != ST_OK) {
        return rc;
    }
    if ((rc = lex_skill(tv->tokens[3], skill, sizeof(skill), err)) != ST_OK) {
        return rc;
    }
    if ((rc = lex_int(tv->tokens[4], 5, 600, &minutes, err)) != ST_OK) {
        return rc;
    }
    if ((rc = lex_int(tv->tokens[5], 1, 5, &difficulty, err)) != ST_OK) {
        return rc;
    }
    Session session;
    rc = dom_build_session(sid, lang, skill, minutes, difficulty, &session, err);
    if (rc != ST_OK) {
        return rc;
    }
    rc = reg_add(&engine->reg, &session, err);
    if (rc != ST_OK) {
        return rc;
    }
    rc = jrn_record_register(&engine->jrn, sid, err);
    if (rc != ST_OK) {
        return rc;
    }
    printf("OK id=%" PRId64 " status=%s\n", sid, session.status);
    return ST_OK;
}

StatusCode ops_log(Engine *engine, const TokenVec *tv, Err *err) {
    StatusCode rc = lex_require_arity(tv, 4, err);
    if (rc != ST_OK) {
        return rc;
    }
    int64_t sid = 0;
    int64_t minutes = 0;
    int64_t score = 0;
    if ((rc = lex_int(tv->tokens[1], 1, 999999, &sid, err)) != ST_OK) {
        return rc;
    }
    if ((rc = lex_int(tv->tokens[2], 1, 600, &minutes, err)) != ST_OK) {
        return rc;
    }
    if ((rc = lex_int(tv->tokens[3], 0, 10000, &score, err)) != ST_OK) {
        return rc;
    }
    Session *session = NULL;
    rc = reg_require(&engine->reg, sid, &session, err);
    if (rc != ST_OK) {
        return rc;
    }
    Session snapshot = *session;
    rc = jrn_record_snapshot(&engine->jrn, JRN_LOG, &snapshot, err);
    if (rc != ST_OK) {
        return rc;
    }
    rc = dom_apply_log(session, minutes, score, err);
    if (rc != ST_OK) {
        return rc;
    }
    printf("OK id=%" PRId64 " logs=%" PRId64 " total=%" PRId64 " score=%" PRId64
           " pace=%" PRId64 " overrun=%d\n",
           session->sid, session->logs, session->actual, session->score,
           dom_pace_bps(session), dom_overrun(session));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const TokenVec *tv, Err *err) {
    StatusCode rc = lex_require_arity(tv, 2, err);
    if (rc != ST_OK) {
        return rc;
    }
    int64_t sid = 0;
    if ((rc = lex_int(tv->tokens[1], 1, 999999, &sid, err)) != ST_OK) {
        return rc;
    }
    Session *session = NULL;
    rc = reg_require(&engine->reg, sid, &session, err);
    if (rc != ST_OK) {
        return rc;
    }
    Session snapshot = *session;
    rc = jrn_record_snapshot(&engine->jrn, JRN_REMOVE, &snapshot, err);
    if (rc != ST_OK) {
        return rc;
    }
    rc = reg_remove(&engine->reg, sid, err);
    if (rc != ST_OK) {
        return rc;
    }
    printf("OK removed=%" PRId64 " remaining=%d\n", sid, reg_count(&engine->reg));
    return ST_OK;
}
