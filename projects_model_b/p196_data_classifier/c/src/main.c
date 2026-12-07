#include "common.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static bool decode_point(const Token *tokens, int64_t *x, int64_t *y,
                         const char **error) {
    Decoded dx = lex_coord(tokens[3].text);
    if (dx.error != NULL) {
        *error = dx.error;
        return false;
    }
    Decoded dy = lex_coord(tokens[4].text);
    if (dy.error != NULL) {
        *error = dy.error;
        return false;
    }
    *x = dx.value;
    *y = dy.value;
    return true;
}

static bool parse_sample(const Token *tokens, Sample *sample, const char **error) {
    if (!lex_identifier(tokens[1].text) || !lex_label(tokens[2].text)) {
        *error = "SYNTAX";
        return false;
    }
    int64_t x = 0;
    int64_t y = 0;
    if (!decode_point(tokens, &x, &y, error)) {
        return false;
    }
    *sample = dom_make_sample(tokens[1].text, tokens[2].text, x, y);
    return true;
}

static bool dispatch(OpsEngine *engine, Token *tokens, size_t count) {
    const char *command = tokens[0].text;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            print_error("ARGS");
        }
        return true;
    }
    if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
        strcmp(command, "REMOVE") == 0) {
        size_t wanted = strcmp(command, "REMOVE") == 0 ? 2 : 5;
        if (count != wanted) {
            print_error("ARGS");
            return false;
        }
    }
    Result result;
    if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0) {
        Sample sample;
        const char *error = NULL;
        if (!parse_sample(tokens, &sample, &error)) {
            print_error(error);
            return false;
        }
        if (strcmp(command, "REGISTER") == 0) {
            ops_register(engine, &sample, &result);
        } else {
            ops_update(engine, &sample, &result);
        }
        met_print_result(stdout, &result);
        return false;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (!lex_identifier(tokens[1].text)) {
            print_error("SYNTAX");
            return false;
        }
        ops_remove(engine, tokens[1].text, &result);
        met_print_result(stdout, &result);
        return false;
    }
    if (strcmp(command, "TRAIN") == 0) {
        if (count != 1) {
            print_error("ARGS");
            return false;
        }
        ops_train(engine, &result);
        met_print_result(stdout, &result);
        return false;
    }
    if (strcmp(command, "PREDICT") == 0) {
        if (count != 3) {
            print_error("ARGS");
            return false;
        }
        Decoded x = lex_coord(tokens[1].text);
        Decoded y = lex_coord(tokens[2].text);
        const char *error = x.error != NULL ? x.error : y.error;
        if (error != NULL) {
            print_error(error);
            return false;
        }
        ops_predict(engine, x.value, y.value, &result);
        met_print_result(stdout, &result);
        return false;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (count > 3) {
            print_error("ARGS");
            return false;
        }
        size_t limit = 5;
        int minimum = 0;
        if (count >= 2) {
            Decoded parsed = lex_int(tokens[1].text, 1, 10);
            if (parsed.error != NULL) {
                print_error(parsed.error);
                return false;
            }
            limit = (size_t)parsed.value;
        }
        if (count == 3) {
            Decoded parsed = lex_int(tokens[2].text, 0, 10000);
            if (parsed.error != NULL) {
                print_error(parsed.error);
                return false;
            }
            minimum = (int)parsed.value;
        }
        ops_leaderboard(engine, limit, minimum, &result);
        met_print_result(stdout, &result);
        return false;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (count > 2) {
            print_error("ARGS");
            return false;
        }
        size_t steps = 1;
        if (count == 2) {
            Decoded parsed = lex_int(tokens[1].text, 1, 20);
            if (parsed.error != NULL) {
                print_error(parsed.error);
                return false;
            }
            steps = (size_t)parsed.value;
        }
        ops_rollback(engine, steps, &result);
        met_print_result(stdout, &result);
        return false;
    }
    print_error("UNKNOWN");
    return false;
}

int main(void) {
    OpsEngine engine;
    ops_init(&engine);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Token tokens[MAX_TOKENS];
        size_t count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (dispatch(&engine, tokens, count)) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
