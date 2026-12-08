#include "common.h"

static const char *status_code_text(StatusCode code)
{
    switch (code) {
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BAD_ARG:
            return "ARG";
        case ST_DOMAIN:
            return "DOMAIN";
        case ST_EMPTY:
            return "EMPTY";
        case ST_STATE:
            return "STATE";
        case ST_BLOCKED:
            return "BLOCKED";
        case ST_NOT_FOUND:
            return "EMPTY";
        default:
            return "INTERNAL";
    }
}

int main(void)
{
    Engine engine;
    char raw[512];
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    engine.stop = false;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Option options[LEX_MAX_OPTS];
        int count = 0;
        char command[32];
        StatusCode rc = lex_tokenize(raw, command, sizeof(command), options, &count);
        if (rc != ST_OK) {
            printf("ERR %s\n", status_code_text(rc));
            continue;
        }
        if (command[0] == '\0') {
            continue;
        }
        rc = ops_execute(&engine, command, options, count);
        if (rc != ST_OK) {
            printf("ERR %s\n", status_code_text(rc));
        } else {
            for (int i = 0; i < engine.out.count; i += 1) {
                printf("%s\n", engine.out.text[i]);
            }
        }
        if (engine.stop) {
            break;
        }
    }
    return 0;
}
