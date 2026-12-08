#include "common.h"

static StatusCode dispatch(Engine *engine, const char *command, const Lexed *lexed,
                           char *out, size_t cap, bool *stop) {
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (lexed->ntokens > 0) {
            return ST_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(engine, lexed, out, cap);
    }
    if (strcmp(command, "ADJUST") == 0) {
        return ops_adjust(engine, lexed, out, cap);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, lexed, out, cap);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, lexed, out, cap);
    }
    Color colors[REG_CAP];
    int count = 0;
    reg_values(&engine->registry, colors, &count);
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(colors, count, lexed, out, cap);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_leaderboard(colors, count, lexed, out, cap);
    }
    if (strcmp(command, "REPORT") == 0) {
        if (lexed->ntokens > 0) {
            return ST_SYNTAX;
        }
        met_report(colors, count, out, cap);
        return ST_OK;
    }
    return ST_UNKNOWN_CMD;
}

bool run_session(void) {
    Engine engine;
    if (ops_init(&engine) != ST_OK) {
        printf("ERR EMPTY\n");
        return false;
    }
    char line[MAX_LINE + 8];
    bool stopped = false;
    while (!stopped && fgets(line, sizeof(line), stdin) != NULL) {
        const size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
        }
        if (length > 0 && line[length > 1 ? length - 2 : 0] == '\r') {
            line[length > 1 ? length - 2 : 0] = '\0';
        }
        Lexed lexed;
        StatusCode status = lex_line(line, &lexed);
        if (status == ST_OK && lexed.command[0] == '\0') {
            continue;
        }
        char out[OUT_CAP];
        out[0] = '\0';
        if (status == ST_OK) {
            status = dispatch(&engine, lexed.command, &lexed, out, sizeof(out), &stopped);
        }
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
        } else if (!stopped) {
            printf("%s\n", out);
        }
    }
    jrn_free(&engine.journal);
    return true;
}

int main(void) {
    run_session();
    return 0;
}
