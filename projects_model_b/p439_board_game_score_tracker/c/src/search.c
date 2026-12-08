#include "common.h"

int srch_compare(const Player *left, const Player *right) {
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    int name_order = strcmp(left->name, right->name);
    if (name_order != 0) {
        return name_order < 0 ? -1 : 1;
    }
    if (left->pid == right->pid) {
        return 0;
    }
    return left->pid < right->pid ? -1 : 1;
}

static int srch_qsort_cmp(const void *left, const void *right) {
    return srch_compare((const Player *)left, (const Player *)right);
}

static Player *srch_alloc(Registry *reg) {
    size_t cap = reg->used == 0 ? 1 : reg->used;
    return (Player *)malloc(cap * sizeof(Player));
}

StatusCode srch_filter(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err) {
    char game[GAME_MAX_LEN + 1];
    int64_t floor = 0;
    if (!lex_arity(tokens, 3, 3, err)) {
        return err->code;
    }
    if (!lex_decode_game(tokens->tokens[1], game, err)) {
        return err->code;
    }
    if (!lex_decode_int(tokens->tokens[2], -10000, 10000, "min_score", &floor, err)) {
        return err->code;
    }
    Player *rows = srch_alloc(eng->reg);
    if (rows == NULL) {
        err->code = ST_BAD_ARG;
        err->field = "memory";
        snprintf(err->value, sizeof(err->value), "0");
        return err->code;
    }
    size_t count = reg_collect(eng->reg, game, rows, eng->reg->used);
    size_t kept = 0;
    for (size_t index = 0; index < count; index++) {
        if (rows[index].score < floor) {
            continue;
        }
        rows[kept] = rows[index];
        kept++;
    }
    qsort(rows, kept, sizeof(Player), srch_qsort_cmp);
    out_line(out, "OK FILTER game=%s min_score=%" PRId64 " count=%" PRId64,
             game, floor, (int64_t)kept);
    for (size_t index = 0; index < kept; index++) {
        out_line(out, "ROW id=%" PRId64 " name=%s score=%" PRId64 " plays=%" PRId64,
                 rows[index].pid, rows[index].name, rows[index].score, rows[index].plays);
    }
    free(rows);
    return ST_OK;
}

StatusCode srch_leaderboard(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err) {
    char game[GAME_MAX_LEN + 1];
    int64_t depth = 0;
    if (!lex_arity(tokens, 3, 3, err)) {
        return err->code;
    }
    if (!lex_decode_game(tokens->tokens[1], game, err)) {
        return err->code;
    }
    if (!lex_decode_limit(tokens->tokens[2], 1, 50, "k", &depth, err)) {
        return err->code;
    }
    Player *rows = srch_alloc(eng->reg);
    if (rows == NULL) {
        err->code = ST_BAD_ARG;
        err->field = "memory";
        snprintf(err->value, sizeof(err->value), "0");
        return err->code;
    }
    size_t count = reg_collect(eng->reg, game, rows, eng->reg->used);
    qsort(rows, count, sizeof(Player), srch_qsort_cmp);
    size_t shown = count;
    if ((int64_t)shown > depth) {
        shown = (size_t)depth;
    }
    out_line(out, "OK LEADERBOARD game=%s top=%" PRId64 " count=%" PRId64,
             game, depth, (int64_t)shown);
    for (size_t index = 0; index < shown; index++) {
        out_line(out, "RANK pos=%" PRId64 " id=%" PRId64 " score=%" PRId64 " plays=%" PRId64,
                 (int64_t)(index + 1), rows[index].pid, rows[index].score, rows[index].plays);
    }
    free(rows);
    return ST_OK;
}
