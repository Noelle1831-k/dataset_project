#include "common.h"

static const char *status_name(StatusCode status)
{
    switch (status) {
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_DUPLICATE:
        return "DUPLICATE";
    case ST_RANGE:
        return "RANGE";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_OK:
    default:
        return "OK";
    }
}

int main(void)
{
    Engine engine;
    ops_init(&engine);
    char line[MAX_INPUT];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command;
        StatusCode status = lex_decode(line, &command);
        if (status != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (command.command[0] == '\0') {
            continue;
        }
        if (strcmp(command.command, "EXIT") == 0 ||
            strcmp(command.command, "QUIT") == 0) {
            if (command.field_count > 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        status = ops_execute(&engine, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
        }
    }
    return 0;
}
