#include "common.h"

const char *st_name(StatusCode code) {
    switch (code) {
        case ST_OK:
            return "OK";
        case ST_BAD_ARG:
            return "BAD_ARG";
        case ST_BAD_SYNTAX:
            return "BAD_SYNTAX";
        case ST_UNKNOWN:
            return "UNKNOWN_CMD";
        case ST_EXISTS:
            return "EXISTS";
        case ST_NO_MOTIF:
            return "NO_MOTIF";
        case ST_NO_PANEL:
            return "NO_PANEL";
        case ST_NO_SLOT:
            return "NO_SLOT";
        case ST_NO_HISTORY:
            return "NO_HISTORY";
        case ST_LIMIT:
            return "LIMIT";
        case ST_EMPTY:
            return "EMPTY";
        case ST_STOP:
            return "STOP";
        default:
            return "BAD_SYNTAX";
    }
}

int main(void) {
    static Registry registry;
    static Journal journal;
    static char line[LINE_MAX_LEN];
    Engine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        StatusCode status = ops_dispatch(&engine, line);
        if (status == ST_STOP) {
            break;
        }
        if (status != ST_OK && status != ST_EMPTY) {
            printf("ERR %s\n", st_name(status));
        }
    }
    return 0;
}
