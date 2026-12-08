#include "common.h"

static const char *const CREATE_KEYS[] = {"id", "board", "players", "difficulty", "resources"};
static const char *const CONFIG_KEYS[] = {"id", "key", "value"};
static const char *const MISSION_KEYS[] = {"id", "name", "target", "type"};
static const char *const SCORE_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"n"};
static const char *const CONFIG_FIELDS[] = {"board", "players", "difficulty", "resources"};

static void fail(LineBuf *out, StatusCode code) {
    lb_printf(out, "ERR %s", status_text(code));
}

void ops_init(Engine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
}

void ops_free(Engine *engine) {
    reg_free(&engine->reg);
    jrn_free(&engine->jrn);
}

void ops_create(Engine *engine, const Line *line, LineBuf *out) {
    if (!lex_no_extra(line, CREATE_KEYS, 5)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    const char *cid = lex_value(line, "id");
    if (cid == NULL || !lex_pattern_id(cid, 16)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    char board[8];
    StatusCode code = ST_OK;
    if (!lex_word_field(line, "board", BOARDS, BOARD_COUNT, board, sizeof(board),
                        &code, true)) {
        fail(out, code);
        return;
    }
    int64_t players = 0;
    if (!lex_int_field(line, "players", 2, 6, &players, &code, true)) {
        fail(out, code);
        return;
    }
    int64_t difficulty = 0;
    if (!lex_int_field(line, "difficulty", 1, 5, &difficulty, &code, true)) {
        fail(out, code);
        return;
    }
    int64_t resources = 0;
    if (!lex_int_field(line, "resources", 0, 9999, &resources, &code, true)) {
        fail(out, code);
        return;
    }
    if (reg_has(&engine->reg, cid)) {
        fail(out, ST_DUPLICATE);
        return;
    }
    jrn_record(&engine->jrn, reg_snapshot(&engine->reg));
    Challenge challenge;
    memset(&challenge, 0, sizeof(challenge));
    snprintf(challenge.cid, sizeof(challenge.cid), "%s", cid);
    snprintf(challenge.board, sizeof(challenge.board), "%s", board);
    challenge.players = players;
    challenge.difficulty = difficulty;
    challenge.resources = resources;
    reg_add(&engine->reg, &challenge);
    int64_t score = met_score(&challenge);
    lb_printf(out, "OK CREATE id=%s score=%" PRId64 " tier=%s", cid, score,
              met_tier(score));
}

void ops_config(Engine *engine, const Line *line, LineBuf *out) {
    if (!lex_no_extra(line, CONFIG_KEYS, 3)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    const char *cid = lex_value(line, "id");
    if (cid == NULL || !lex_pattern_id(cid, 16)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    char key[16];
    StatusCode code = ST_OK;
    if (!lex_word_field(line, "key", CONFIG_FIELDS, 4, key, sizeof(key), &code, true)) {
        fail(out, code);
        return;
    }
    int64_t number = 0;
    char text[8] = "";
    if (strcmp(key, "board") == 0) {
        if (!lex_word_field(line, "value", BOARDS, BOARD_COUNT, text, sizeof(text),
                            &code, true)) {
            fail(out, code);
            return;
        }
    } else {
        int64_t low = 0;
        int64_t high = 9999;
        if (strcmp(key, "players") == 0) {
            low = 2;
            high = 6;
        } else if (strcmp(key, "difficulty") == 0) {
            low = 1;
            high = 5;
        }
        if (!lex_int_field(line, "value", low, high, &number, &code, true)) {
            fail(out, code);
            return;
        }
    }
    Challenge *challenge = reg_find(&engine->reg, cid);
    if (challenge == NULL) {
        fail(out, ST_NOT_FOUND);
        return;
    }
    jrn_record(&engine->jrn, reg_snapshot(&engine->reg));
    dom_set_config(challenge, key, number, text);
    int64_t rev = reg_bump(&engine->reg);
    lb_printf(out, "OK CONFIG id=%s rev=%" PRId64, cid, rev);
}

void ops_mission(Engine *engine, const Line *line, LineBuf *out) {
    if (!lex_no_extra(line, MISSION_KEYS, 4)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    const char *cid = lex_value(line, "id");
    const char *name = lex_value(line, "name");
    if (cid == NULL || name == NULL || !lex_pattern_id(cid, 16) ||
        !lex_pattern_id(name, 12)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    int64_t target = 0;
    StatusCode code = ST_OK;
    if (!lex_int_field(line, "target", 1, 99, &target, &code, true)) {
        fail(out, code);
        return;
    }
    char kind[16];
    snprintf(kind, sizeof(kind), "CONQUER");
    if (!lex_word_field(line, "type", KINDS, KIND_COUNT, kind, sizeof(kind),
                        &code, false)) {
        fail(out, code);
        return;
    }
    Challenge *challenge = reg_find(&engine->reg, cid);
    if (challenge == NULL) {
        fail(out, ST_NOT_FOUND);
        return;
    }
    if (challenge->mission_count >= MAX_MISSIONS) {
        fail(out, ST_LIMIT);
        return;
    }
    for (int i = 0; i < challenge->mission_count; ++i) {
        if (strcmp(challenge->missions[i].name, name) == 0) {
            fail(out, ST_DUPLICATE);
            return;
        }
    }
    jrn_record(&engine->jrn, reg_snapshot(&engine->reg));
    StatusCode attached = dom_attach(challenge, name, kind, target);
    if (attached != ST_OK) {
        fail(out, attached);
        return;
    }
    reg_bump(&engine->reg);
    lb_printf(out, "OK MISSION id=%s missions=%d targets=%" PRId64, cid,
              dom_mission_count(challenge), dom_targets(challenge));
}

void ops_score(Engine *engine, const Line *line, LineBuf *out) {
    if (!lex_no_extra(line, SCORE_KEYS, 1)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    const char *cid = lex_value(line, "id");
    if (cid == NULL || !lex_pattern_id(cid, 16)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    Challenge *challenge = reg_find(&engine->reg, cid);
    if (challenge == NULL) {
        fail(out, ST_NOT_FOUND);
        return;
    }
    int64_t score = met_score(challenge);
    char alerts[64];
    met_alerts(challenge, alerts, sizeof(alerts));
    lb_printf(out, "OK SCORE id=%s score=%" PRId64 " tier=%s alerts=%s", cid,
              score, met_tier(score), alerts);
}

void ops_rollback(Engine *engine, const Line *line, LineBuf *out) {
    if (!lex_no_extra(line, ROLLBACK_KEYS, 1)) {
        fail(out, ST_BAD_ARG);
        return;
    }
    int64_t steps = 0;
    StatusCode code = ST_OK;
    if (!lex_int_field(line, "n", 1, 200, &steps, &code, true)) {
        fail(out, code);
        return;
    }
    Snapshot target;
    StatusCode undone = jrn_undo(&engine->jrn, (int)steps, &target);
    if (undone != ST_OK) {
        fail(out, undone);
        return;
    }
    reg_restore(&engine->reg, &target);
    jrn_release(&target);
    lb_printf(out, "OK ROLLBACK restored=%" PRId64 " rev=%" PRId64, steps,
              engine->reg.rev);
}
