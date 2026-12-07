#include "common.h"

static bool blank_line(const char *line)
{
    for (size_t i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

int main(void)
{
    Registry registry;
    OperationEngine engine;
    char line[MAX_LINE];
    const char *const none[] = {NULL};
    reg_init(&registry);
    ops_init(&engine, &registry);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command;
        StatusCode status;
        if (blank_line(line)) {
            continue;
        }
        status = lex_parse(line, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        if (strcmp(command.name, "EXIT") == 0 ||
            strcmp(command.name, "QUIT") == 0) {
            status = lex_check(&command, none, none);
            if (status != ST_OK) {
                printf("ERR %s\n", st_code(status));
                continue;
            }
            break;
        }
        status = ops_execute(&engine, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
        }
    }
    ops_free(&engine);
    return 0;
}
