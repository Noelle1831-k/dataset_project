#include "common.h"

static char *trim_line(char *text) {
    while (text[0] != '\0' && isspace((unsigned char)text[0])) {
        text += 1;
    }
    size_t length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) {
        text[length - 1] = '\0';
        length -= 1;
    }
    return text;
}

static StatusCode dispatch(Engine *engine, const char *name, const Params *params) {
    if (strcmp(name, "REGISTER") == 0) {
        return ops_register(engine, params);
    }
    if (strcmp(name, "TUNE") == 0) {
        return ops_tune(engine, params);
    }
    if (strcmp(name, "ADVANCE") == 0) {
        return ops_advance(engine, params);
    }
    if (strcmp(name, "REMOVE") == 0) {
        return ops_remove(engine, params);
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        return ops_rollback(engine, params);
    }
    if (strcmp(name, "LEADERBOARD") == 0) {
        return srch_leaderboard(&engine->registry, params);
    }
    if (strcmp(name, "REPORT") == 0) {
        return met_report(&engine->registry, params, engine->tick);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Engine engine;
    if (ops_init(&engine) != ST_OK) {
        return 1;
    }
    char line[LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *command = trim_line(line);
        if (command[0] == '\0') {
            continue;
        }
        char name[VALUE_CAP];
        Params params;
        StatusCode status = lex_tokenize(command, name, &params);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
            continue;
        }
        if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) {
            if (params.count != 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        status = dispatch(&engine, name, &params);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
        }
    }
    ops_free(&engine);
    return 0;
}
