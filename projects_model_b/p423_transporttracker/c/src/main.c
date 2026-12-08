#include "common.h"

static const char *main_error_code(StatusCode st) {
    switch (st) {
    case ST_BAD_ARG:
        return "ERR BADARG";
    case ST_NOT_FOUND:
        return "ERR NOTFOUND";
    case ST_EXISTS:
        return "ERR EXISTS";
    case ST_EMPTY:
        return "ERR EMPTY";
    case ST_RANGE:
        return "ERR RANGE";
    default:
        return "ERR SYNTAX";
    }
}

static int main_is_stop(const char *command) {
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

static StatusCode main_dispatch(Registry *reg, Journal *log, char (*tokens)[LEX_TOKEN_MAX],
                                int argc, Out *out, int *stop) {
    const char *command = tokens[0];
    char (*args)[LEX_TOKEN_MAX] = tokens + 1;
    int nargs = argc - 1;
    *stop = 0;
    if (main_is_stop(command)) {
        if (nargs != 0) {
            return ST_SYNTAX;
        }
        *stop = 1;
        met_out_init(out);
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, log, args, nargs, out);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(reg, log, args, nargs, out);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(reg, log, args, nargs, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(reg, log, args, nargs, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_render_filter(reg, args, nargs, out);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_render_leaderboard(reg, args, nargs, out);
    }
    if (strcmp(command, "REPORT") == 0) {
        if (nargs != 0) {
            return ST_SYNTAX;
        }
        return met_render_report(reg, out);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry reg;
    Journal log;
    Out out;
    char line[1024];
    reg_init(&reg);
    jrn_init(&log);
    met_out_init(&out);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
        int argc = 0;
        int stop = 0;
        int i;
        StatusCode st = lex_split(line, tokens, &argc);
        if (st != ST_OK) {
            printf("%s\n", main_error_code(st));
            continue;
        }
        if (argc == 0) {
            continue;
        }
        st = main_dispatch(&reg, &log, tokens, argc, &out, &stop);
        if (st != ST_OK) {
            printf("%s\n", main_error_code(st));
        } else {
            for (i = 0; i < out.count; i++) {
                printf("%s\n", out.lines[i]);
            }
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
