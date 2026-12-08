#include "common.h"

static StatusCode ops_fail(OpError *err, StatusCode code, const char *field, const char *value) {
    err->code = code;
    err->field = field;
    snprintf(err->value, sizeof(err->value), "%s", value);
    return code;
}

static StatusCode ops_fail_int(OpError *err, StatusCode code, const char *field, int64_t value) {
    err->code = code;
    err->field = field;
    snprintf(err->value, sizeof(err->value), "%" PRId64, value);
    return code;
}

StatusCode ops_register(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err) {
    int64_t pid = 0;
    char name[NAME_MAX_LEN + 1];
    char game[GAME_MAX_LEN + 1];
    if (!lex_arity(tokens, 4, 4, err)) {
        return err->code;
    }
    if (!lex_decode_id(tokens->tokens[1], &pid, err)) {
        return err->code;
    }
    if (!lex_decode_name(tokens->tokens[2], name, err)) {
        return err->code;
    }
    if (!lex_decode_game(tokens->tokens[3], game, err)) {
        return err->code;
    }
    if (reg_find(eng->reg, pid) != NULL) {
        return ops_fail_int(err, ST_DUP, "id", pid);
    }
    Player player = dom_make_player(pid, name, game);
    if (!reg_add(eng->reg, &player)) {
        return ops_fail(err, ST_BAD_ARG, "memory", "0");
    }
    jrn_record_register(eng->jrn, pid);
    out_line(out, "OK REGISTER id=%" PRId64 " name=%s game=%s score=0 plays=0", pid, name, game);
    return ST_OK;
}

StatusCode ops_update(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err) {
    int64_t pid = 0;
    int64_t delta = 0;
    if (!lex_arity(tokens, 3, 3, err)) {
        return err->code;
    }
    if (!lex_decode_id(tokens->tokens[1], &pid, err)) {
        return err->code;
    }
    if (!lex_decode_delta(tokens->tokens[2], &delta, err)) {
        return err->code;
    }
    Player *player = reg_find(eng->reg, pid);
    if (player == NULL) {
        return ops_fail_int(err, ST_NOT_FOUND, "id", pid);
    }
    jrn_record_update(eng->jrn, player);
    int64_t clamped = 0;
    int64_t alert = 0;
    dom_apply_delta(player, delta, &clamped, &alert);
    eng->reg->updates++;
    out_line(out, "OK UPDATE id=%" PRId64 " score=%" PRId64 " delta=%" PRId64
                  " plays=%" PRId64 " clamped=%" PRId64 " alert=%" PRId64,
             pid, player->score, delta, player->plays, clamped, alert);
    return ST_OK;
}

StatusCode ops_remove(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err) {
    int64_t pid = 0;
    if (!lex_arity(tokens, 2, 2, err)) {
        return err->code;
    }
    if (!lex_decode_id(tokens->tokens[1], &pid, err)) {
        return err->code;
    }
    Player *player = reg_find(eng->reg, pid);
    if (player == NULL) {
        return ops_fail_int(err, ST_NOT_FOUND, "id", pid);
    }
    char game[GAME_MAX_LEN + 1];
    snprintf(game, sizeof(game), "%s", player->game);
    int64_t score = player->score;
    jrn_record_remove(eng->jrn, player);
    reg_remove(eng->reg, pid, NULL);
    out_line(out, "OK REMOVE id=%" PRId64 " game=%s score=%" PRId64 " removed=1",
             pid, game, score);
    return ST_OK;
}

StatusCode ops_rollback(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err) {
    int64_t count = 0;
    if (!lex_arity(tokens, 2, 2, err)) {
        return err->code;
    }
    if (!lex_decode_limit(tokens->tokens[1], 1, 100, "count", &count, err)) {
        return err->code;
    }
    int64_t reverted = jrn_revert(eng->jrn, count, eng->reg);
    out_line(out, "OK ROLLBACK requested=%" PRId64 " reverted=%" PRId64 " players=%" PRId64,
             count, reverted, reg_total(eng->reg));
    return ST_OK;
}
