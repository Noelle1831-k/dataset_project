#include "common.h"

static void print_error(StatusCode code) {
    printf("ERR %s\n", lex_status_name(code));
}

static void handle_register(Engine *engine, char tokens[][LEX_TOKEN_MAX], int n) {
    if (n != 5) {
        print_error(ST_SYNTAX);
        return;
    }
    if (!lex_valid_id(tokens[1])) {
        print_error(ST_BAD_ID);
        return;
    }
    char role[8];
    if (!lex_role(tokens[2], role)) {
        print_error(ST_BAD_ROLE);
        return;
    }
    int64_t hp = 0;
    int64_t atk = 0;
    StatusCode code = lex_parse_i64(tokens[3], 1, 1000, &hp);
    if (code != ST_OK) {
        print_error(code);
        return;
    }
    code = lex_parse_i64(tokens[4], 1, 500, &atk);
    if (code != ST_OK) {
        print_error(code);
        return;
    }
    char out[160];
    code = ops_register(engine, tokens[1], role, hp, atk, out, sizeof(out));
    if (code == ST_OK) {
        printf("%s\n", out);
    } else {
        print_error(code);
    }
}

static void handle_engage(Engine *engine, char tokens[][LEX_TOKEN_MAX], int n) {
    if (n != 4) {
        print_error(ST_SYNTAX);
        return;
    }
    if (!lex_valid_id(tokens[1]) || !lex_valid_id(tokens[2])) {
        print_error(ST_BAD_ID);
        return;
    }
    int64_t power = 0;
    StatusCode code = lex_parse_i64(tokens[3], 0, 500, &power);
    if (code != ST_OK) {
        print_error(code);
        return;
    }
    char out[180];
    code = ops_engage(engine, tokens[1], tokens[2], power, out, sizeof(out));
    if (code == ST_OK) {
        printf("%s\n", out);
    } else {
        print_error(code);
    }
}

static void handle_report(Engine *engine, char tokens[][LEX_TOKEN_MAX], int n) {
    char role[8] = "";
    bool has_role = false;
    bool has_top = false;
    int64_t top = 3;
    for (int i = 1; i < n; ++i) {
        char key[LEX_TOKEN_MAX];
        char value[LEX_TOKEN_MAX];
        StatusCode code = lex_key_value(tokens[i], key, value);
        if (code != ST_OK) {
            print_error(code);
            return;
        }
        if (strcmp(key, "role") == 0 && !has_role) {
            if (!lex_role(value, role)) {
                print_error(ST_BAD_ROLE);
                return;
            }
            has_role = true;
        } else if (strcmp(key, "top") == 0 && !has_top) {
            code = lex_parse_i64(value, 0, 10, &top);
            if (code != ST_OK) {
                print_error(code);
                return;
            }
            has_top = true;
        } else {
            print_error(ST_BAD_FIELD);
            return;
        }
    }
    Unit selected[MAX_UNITS];
    int selected_count = srch_filter(engine->repo.items, engine->repo.count,
                                     has_role ? role : NULL, selected, MAX_UNITS);
    met_report(selected, selected_count, top);
}

int main(void) {
    Engine engine;
    ops_init(&engine, 64);
    char line[256];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
        int count = lex_split(line, tokens, LEX_MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[LEX_TOKEN_MAX];
        strncpy(command, tokens[0], LEX_TOKEN_MAX - 1);
        command[LEX_TOKEN_MAX - 1] = '\0';
        for (int i = 0; command[i] != '\0'; ++i) {
            command[i] = (char)toupper((unsigned char)command[i]);
        }
        bool stop = false;
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            stop = true;
        } else if (strcmp(command, "INIT") == 0) {
            int64_t capacity = 64;
            StatusCode code = ST_OK;
            if (count == 2) {
                if (strchr(tokens[1], '=') == NULL) {
                    code = lex_parse_i64(tokens[1], 1, 512, &capacity);
                } else {
                    char key[LEX_TOKEN_MAX];
                    char value[LEX_TOKEN_MAX];
                    code = lex_key_value(tokens[1], key, value);
                    if (code == ST_OK && strcmp(key, "capacity") != 0) {
                        code = ST_BAD_FIELD;
                    }
                    if (code == ST_OK) {
                        code = lex_parse_i64(value, 1, 512, &capacity);
                    }
                }
            } else if (count != 1) {
                code = ST_SYNTAX;
            }
            if (code != ST_OK) {
                print_error(code);
            } else {
                ops_init(&engine, capacity);
                printf("OK INIT capacity=%" PRId64 " count=0\n", capacity);
            }
        } else if (strcmp(command, "REGISTER") == 0) {
            handle_register(&engine, tokens, count);
        } else if (strcmp(command, "ENGAGE") == 0) {
            handle_engage(&engine, tokens, count);
        } else if (strcmp(command, "REPORT") == 0) {
            handle_report(&engine, tokens, count);
        } else if (strcmp(command, "REMOVE") == 0) {
            if (count != 2) {
                print_error(ST_SYNTAX);
            } else if (!lex_valid_id(tokens[1])) {
                print_error(ST_BAD_ID);
            } else {
                char out[80];
                StatusCode code = ops_remove(&engine, tokens[1], out, sizeof(out));
                if (code == ST_OK) {
                    printf("%s\n", out);
                } else {
                    print_error(code);
                }
            }
        } else if (strcmp(command, "ROLLBACK") == 0) {
            int64_t steps = 0;
            StatusCode code = count == 2 ? lex_parse_i64(tokens[1], 1, 128, &steps)
                                         : ST_SYNTAX;
            if (code != ST_OK) {
                print_error(code);
            } else {
                int actual = jrn_undo(&engine.journal, &engine.repo, steps);
                printf("OK ROLLBACK undone=%d journal=%d count=%d\n", actual,
                       jrn_remaining(&engine.journal), reg_count(&engine.repo));
            }
        } else {
            print_error(ST_UNKNOWN);
        }
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
