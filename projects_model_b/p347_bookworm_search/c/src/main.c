#include "common.h"

static StatusCode parse_rollback(TokenList *tokens, int64_t *steps) {
    char *keys[LEX_MAX_TOKENS];
    char *values[LEX_MAX_TOKENS];
    if (tokens->count == 0) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < tokens->count; i++) {
        if (!lex_kv(tokens->items[i], &keys[i], &values[i])) {
            return ST_SYNTAX;
        }
        if (strcmp(keys[i], "n") != 0) {
            return ST_BAD_ARG;
        }
        for (int j = 0; j < i; j++) {
            if (strcmp(keys[i], keys[j]) == 0) {
                return ST_BAD_ARG;
            }
        }
    }
    return lex_i64(values[0], 1, 10000, steps);
}

static StatusCode parse_update_tail(TokenList *tokens, char **bid, TokenList *patch) {
    if (tokens->count < 2) {
        return ST_SYNTAX;
    }
    if (!lex_valid_id(tokens->items[0])) {
        return ST_BAD_ARG;
    }
    *bid = tokens->items[0];
    patch->count = tokens->count - 1;
    for (int i = 0; i < patch->count; i++) {
        patch->items[i] = tokens->items[i + 1];
    }
    return ST_OK;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);

    char line[LINE_MAX_LEN];
    char reply[RENDER_MAX_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *verb = NULL;
        char *tail = NULL;
        if (!lex_split_command(line, &verb, &tail)) {
            continue;
        }
        LineBuf out;
        lines_init(&out);
        StatusCode code = ST_OK;
        bool stop = false;
        TokenList tokens;
        tokens.count = 0;

        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            if (tail[0] != '\0') {
                code = ST_SYNTAX;
            } else {
                stop = true;
            }
        } else if (strcmp(verb, "REGISTER") == 0) {
            TokenList fields;
            int arity = lex_split_pipe(tail, &fields);
            if (arity < 0) {
                code = ST_SYNTAX;
            } else {
                Book book;
                code = dom_book_from_fields(&fields, &book);
                if (code == ST_OK) {
                    code = ops_register(&registry, &journal, &book, reply, sizeof(reply));
                    if (code == ST_OK) {
                        lines_push(&out, reply);
                    }
                }
            }
        } else if (strcmp(verb, "UPDATE") == 0) {
            lex_split_ws(tail, &tokens);
            char *bid = NULL;
            TokenList patch;
            code = parse_update_tail(&tokens, &bid, &patch);
            if (code == ST_OK) {
                code = dom_check_patch_keys(&patch);
            }
            if (code == ST_OK) {
                code = ops_update(&registry, &journal, bid, &patch, reply, sizeof(reply));
                if (code == ST_OK) {
                    lines_push(&out, reply);
                }
            }
        } else if (strcmp(verb, "REMOVE") == 0) {
            lex_split_ws(tail, &tokens);
            if (tokens.count != 1 || !lex_valid_id(tokens.items[0])) {
                code = ST_BAD_ARG;
            } else {
                code = ops_remove(&registry, &journal, tokens.items[0], reply, sizeof(reply));
                if (code == ST_OK) {
                    lines_push(&out, reply);
                }
            }
        } else if (strcmp(verb, "SEARCH") == 0) {
            lex_split_ws(tail, &tokens);
            code = srch_run(&registry, &tokens, &out);
        } else if (strcmp(verb, "LEADERBOARD") == 0) {
            lex_split_ws(tail, &tokens);
            code = srch_leaderboard(&registry, &tokens, &out);
        } else if (strcmp(verb, "REPORT") == 0) {
            lex_split_ws(tail, &tokens);
            code = met_report(&registry, &tokens, &out);
        } else if (strcmp(verb, "ROLLBACK") == 0) {
            lex_split_ws(tail, &tokens);
            int64_t steps = 0;
            code = parse_rollback(&tokens, &steps);
            if (code == ST_OK) {
                code = ops_rollback(&registry, &journal, steps, &out);
            }
        } else {
            code = ST_UNKNOWN_CMD;
        }

        if (code != ST_OK) {
            printf("ERR %s\n", st_code(code));
        } else {
            for (size_t i = 0; i < out.len; i++) {
                printf("%s\n", out.lines[i]);
            }
        }
        lines_free(&out);
        if (stop) {
            break;
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
