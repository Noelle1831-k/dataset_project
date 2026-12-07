#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "region", "segment", "product",
                                      "quota", "rep", "revenue", "customers", "share"};
static const char *UPDATE_KEYS[] = {"id", "quota", "revenue", "customers",
                                    "share", "rep"};
static const char *REMOVE_KEYS[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"n"};
static const char *LEADERBOARD_KEYS[] = {"k", "region", "segment", "product",
                                         "min_score"};

static StatusCode find_pairs(const TokenList *tokens, const char *allowed[],
                             int count, PairList *pairs) {
    return lex_parse_pairs(tokens, allowed, count, pairs);
}

static StatusCode dispatch(Engine *engine, const TokenList *tokens, char *out,
                           size_t cap, bool *stop) {
    char verb[TOKEN_LEN];
    snprintf(verb, sizeof(verb), "%s", tokens->items[0]);
    for (size_t index = 0; verb[index] != '\0'; index++) {
        verb[index] = (char)toupper((unsigned char)verb[index]);
    }
    PairList pairs;
    StatusCode status;
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        if (tokens->count != 1) return ST_SYNTAX;
        *stop = true;
        return ST_OK;
    }
    if (strcmp(verb, "REGISTER") == 0) {
        status = find_pairs(tokens, REGISTER_KEYS, 9, &pairs);
        return status == ST_OK ? ops_register(engine, &pairs, out, cap) : status;
    }
    if (strcmp(verb, "UPDATE") == 0) {
        status = find_pairs(tokens, UPDATE_KEYS, 6, &pairs);
        return status == ST_OK ? ops_update(engine, &pairs, out, cap) : status;
    }
    if (strcmp(verb, "REMOVE") == 0) {
        status = find_pairs(tokens, REMOVE_KEYS, 1, &pairs);
        return status == ST_OK ? ops_remove(engine, &pairs, out, cap) : status;
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        status = find_pairs(tokens, ROLLBACK_KEYS, 1, &pairs);
        return status == ST_OK ? ops_rollback(engine, &pairs, out, cap) : status;
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        status = find_pairs(tokens, LEADERBOARD_KEYS, 5, &pairs);
        return status == ST_OK ? ops_leaderboard(engine, &pairs, out, cap) : status;
    }
    if (strcmp(verb, "REPORT") == 0) {
        if (tokens->count != 1) return ST_SYNTAX;
        return ops_report(engine, out, cap);
    }
    return ST_SYNTAX;
}

int main(void) {
    Engine *engine = calloc(1, sizeof(Engine));
    if (engine == NULL) return 0;
    reg_init(&engine->reg);
    jrn_init(&engine->journal);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        StatusCode status = lex_tokenize(line, &tokens);
        if (status == ST_OK && tokens.count == 0) continue;
        char out[OUT_LEN];
        bool stop = false;
        if (status == ST_OK) {
            status = dispatch(engine, &tokens, out, sizeof(out), &stop);
        }
        if (status == ST_OK) {
            if (!stop) printf("%s\n", out);
        } else {
            printf("ERR %s\n", lex_error_name(status));
        }
        if (stop) break;
    }
    free(engine);
    return 0;
}
