#include "common.h"

static void route(Registry *registry, Journal *journal, const TokenList *tokens,
                  const char *command, Response *out)
{
    char id[MAX_ID + 1];
    char category[MAX_CAT + 1];
    int64_t amount;
    int64_t number;
    ErrCode error;
    if (strcmp(command, "REGISTER") == 0) {
        if (tokens->count != 4) {
            resp_err(out, EC_SYNTAX);
            return;
        }
        error = lex_id(tokens->tokens[1], id);
        if (error == EC_OK) {
            error = lex_category(tokens->tokens[2], category);
        }
        if (error == EC_OK) {
            error = lex_amount(tokens->tokens[3], &amount);
        }
        if (error != EC_OK) {
            resp_err(out, error);
            return;
        }
        ops_register(registry, journal, id, category, amount, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        if (tokens->count != 4) {
            resp_err(out, EC_SYNTAX);
            return;
        }
        error = lex_id(tokens->tokens[1], id);
        if (error == EC_OK) {
            error = lex_category(tokens->tokens[2], category);
        }
        if (error == EC_OK) {
            error = lex_amount(tokens->tokens[3], &amount);
        }
        if (error != EC_OK) {
            resp_err(out, error);
            return;
        }
        ops_update(registry, journal, id, category, amount, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        if (tokens->count != 2) {
            resp_err(out, EC_SYNTAX);
            return;
        }
        error = lex_id(tokens->tokens[1], id);
        if (error != EC_OK) {
            resp_err(out, error);
            return;
        }
        ops_remove(registry, journal, id, out);
    } else if (strcmp(command, "BUDGET") == 0) {
        if (tokens->count != 3) {
            resp_err(out, EC_SYNTAX);
            return;
        }
        error = lex_category(tokens->tokens[1], category);
        if (error == EC_OK) {
            error = lex_amount(tokens->tokens[2], &amount);
        }
        if (error != EC_OK) {
            resp_err(out, error);
            return;
        }
        ops_budget(registry, journal, category, amount, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        if (tokens->count != 2) {
            resp_err(out, EC_SYNTAX);
            return;
        }
        error = lex_steps(tokens->tokens[1], &number);
        if (error != EC_OK) {
            resp_err(out, error);
            return;
        }
        ops_rollback(registry, journal, (int)number, out);
    } else if (strcmp(command, "REPORT") == 0) {
        if (tokens->count == 1) {
            ops_report(registry, NULL, out);
        } else if (tokens->count == 2) {
            error = lex_category(tokens->tokens[1], category);
            if (error != EC_OK) {
                resp_err(out, error);
                return;
            }
            ops_report(registry, category, out);
        } else {
            resp_err(out, EC_SYNTAX);
        }
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        if (tokens->count != 2 && tokens->count != 3) {
            resp_err(out, EC_SYNTAX);
            return;
        }
        error = lex_k(tokens->tokens[1], &number);
        if (error != EC_OK) {
            resp_err(out, error);
            return;
        }
        if (tokens->count == 3) {
            error = lex_category(tokens->tokens[2], category);
            if (error != EC_OK) {
                resp_err(out, error);
                return;
            }
            ops_leaderboard(registry, (int)number, category, out);
        } else {
            ops_leaderboard(registry, (int)number, NULL, out);
        }
    } else {
        resp_err(out, EC_UNKNOWN_COMMAND);
    }
}

int main(void)
{
    char line[MAX_LINE_TEXT * 8];
    char command[16];
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        Response response;
        ErrCode error = lex_tokenize(line, &tokens);
        int i;
        if (error != EC_OK) {
            printf("ERR %s\n", lex_err_name(error));
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        error = lex_command(&tokens, command);
        if (error != EC_OK) {
            printf("ERR %s\n", lex_err_name(error));
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            printf("BYE\n");
            break;
        }
        resp_reset(&response);
        route(&registry, &journal, &tokens, command, &response);
        for (i = 0; i < response.count; i++) {
            printf("%s\n", response.lines[i]);
        }
    }
    return 0;
}
