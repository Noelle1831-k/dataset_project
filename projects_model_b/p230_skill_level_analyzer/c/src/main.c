#include "common.h"

static const char *error_for(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG:
            return "ERR ARG";
        case ST_NOT_FOUND:
            return "ERR NOTFOUND";
        case ST_CONFLICT:
            return "ERR EXISTS";
        case ST_NO_HISTORY:
            return "ERR NOHISTORY";
        case ST_SYNTAX:
            return "ERR SYNTAX";
        case ST_UNKNOWN:
            return "ERR UNKNOWN";
        default:
            return "ERR ARG";
    }
}

static StatusCode route(OperationEngine *engine, Registry *registry,
                        const LexedLine *line, Output *out,
                        char *message, size_t capacity, bool *stop) {
    *stop = false;
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->count != 0) {
            return ST_BAD_ARG;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(engine, line, message, capacity);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        return ops_update(engine, line, message, capacity);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return ops_remove(engine, line, message, capacity);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, line, message, capacity);
    }
    if (strcmp(line->command, "QUERY") == 0) {
        return srch_query(registry, line, out);
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, line, out);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        if (line->count != 0) {
            return ST_BAD_ARG;
        }
        return met_report(registry, out);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexedLine parsed;
        if (!lex_parse(line, &parsed)) {
            continue;
        }
        if (parsed.status == ST_SYNTAX) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (parsed.status == ST_BAD_ARG) {
            printf("ERR ARG\n");
            continue;
        }
        Output out;
        met_out_init(&out);
        char message[OUT_WIDTH];
        message[0] = '\0';
        bool stop = false;
        StatusCode status = route(&engine, &registry, &parsed, &out,
                                  message, sizeof(message), &stop);
        if (status != ST_OK) {
            printf("%s\n", error_for(status));
        } else if (message[0] != '\0') {
            printf("%s\n", message);
        }
        for (int i = 0; i < out.count; i++) {
            printf("%s\n", out.lines[i]);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
