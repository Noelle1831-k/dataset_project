#include "common.h"

int route(OperationEngine *eng, const char *line, OutBuf *out) {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    char command[MAX_TOKEN_LEN];
    int ntok = lex_tokenize(line, tokens, MAX_TOKENS);
    if (ntok == 0) {
        return 0;
    }
    if (!lex_decode_command(tokens[0], command)) {
        met_emit(out, "ERR UNKNOWN");
        return 0;
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(eng, tokens + 1, ntok - 1, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(eng, tokens + 1, ntok - 1, out);
    } else if (strcmp(command, "GRID") == 0) {
        ops_grid(eng, tokens + 1, ntok - 1, out);
    } else if (strcmp(command, "LAYER") == 0) {
        ops_layer(eng, tokens + 1, ntok - 1, out);
    } else if (strcmp(command, "FILTER") == 0) {
        ops_filter(eng, tokens + 1, ntok - 1, out);
    } else if (strcmp(command, "RENDER") == 0) {
        ops_render(eng, tokens + 1, ntok - 1, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(eng, tokens + 1, ntok - 1, out);
    } else {
        met_emit(out, "ERR UNKNOWN");
    }
    return 0;
}

int main(void) {
    char line[MAX_LINE * 2];
    Registry reg;
    Journal jrn;
    OperationEngine eng;
    OutBuf out;

    reg_init(&reg);
    jrn_init(&jrn);
    eng.reg = &reg;
    eng.jrn = &jrn;

    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int stop;
        int i;
        out.count = 0;
        stop = route(&eng, line, &out);
        for (i = 0; i < out.count; i += 1) {
            fputs(out.lines[i], stdout);
            fputs("\n", stdout);
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&jrn);
    return 0;
}
