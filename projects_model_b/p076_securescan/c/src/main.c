#include "common.h"

static const char *err_code(StatusCode status)
{
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NO_ID";
    case ST_EMPTY:
        return "EMPTY";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_DUP:
        return "DUP_ID";
    case ST_POLICY:
        return "POLICY";
    case ST_RANGE:
        return "RANGE";
    case ST_UNKNOWN:
        return "UNKNOWN";
    case ST_BAD_ID:
        return "BAD_ID";
    case ST_BAD_TARGET:
        return "BAD_TARGET";
    case ST_BAD_RISK:
        return "BAD_RISK";
    case ST_BAD_CATEGORY:
        return "BAD_CATEGORY";
    case ST_BAD_SIZE:
        return "BAD_SIZE";
    case ST_BAD_STATUS:
        return "BAD_STATUS";
    case ST_BAD_FIELD:
        return "BAD_FIELD";
    case ST_BAD_OP:
        return "BAD_OP";
    case ST_BAD_K:
        return "BAD_K";
    default:
        return "UNKNOWN";
    }
}

int main(void)
{
    Registry reg;
    Journal jrn;
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
    char line[4096];
    char out[256];
    reg_init(&reg);
    jrn_init(&jrn);
    while (fgets(line, sizeof line, stdin) != NULL) {
        int count = lex_tokenize(line, tokens, LEX_MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        StatusCode status = ST_OK;
        int emit_line = 0;
        int should_stop = 0;
        out[0] = '\0';
        if (strcmp(tokens[0], "REGISTER") == 0) {
            status = ops_register(&reg, &jrn, tokens,
                                  count, out, sizeof out);
            emit_line = 1;
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            status = ops_update(&reg, &jrn, tokens,
                                count, out, sizeof out);
            emit_line = 1;
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            status = ops_remove(&reg, &jrn, tokens,
                                count, out, sizeof out);
            emit_line = 1;
        } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
            status = ops_rollback(&reg, &jrn, tokens,
                                  count, out, sizeof out);
            emit_line = 1;
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            status = srch_filter(&reg, tokens,
                                 count, stdout);
        } else if (strcmp(tokens[0], "LEADERBOARD") == 0) {
            status = srch_leaderboard(&reg, tokens,
                                      count, stdout);
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            status = met_report(&reg, tokens,
                                count, stdout);
        } else if (strcmp(tokens[0], "EXIT") == 0 ||
                   strcmp(tokens[0], "QUIT") == 0) {
            if (count > 1) {
                status = ST_SYNTAX;
            } else {
                should_stop = 1;
            }
        } else {
            status = ST_UNKNOWN;
        }
        if (should_stop) {
            break;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", err_code(status));
        } else if (emit_line) {
            printf("%s\n", out);
        }
    }
    return 0;
}
