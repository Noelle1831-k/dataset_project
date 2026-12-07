#include "common.h"

int main(void) {
    static Engine engine;
    char raw[MAX_LINE];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Command command;
        Output out;
        StatusCode status = lex_parse(raw, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
            continue;
        }
        if (command.blank) continue;
        if (strcmp(command.name, "EXIT") == 0 ||
            strcmp(command.name, "QUIT") == 0) {
            if (command.argc > 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        if (strcmp(command.name, "INIT") == 0) {
            status = ops_init(&engine, &command, &out);
        } else if (strcmp(command.name, "REGISTER") == 0) {
            status = ops_register(&engine, &command, &out);
        } else if (strcmp(command.name, "ACT") == 0) {
            status = ops_act(&engine, &command, &out);
        } else if (strcmp(command.name, "ZONE") == 0) {
            status = ops_zone(&engine, &command, &out);
        } else if (strcmp(command.name, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &command, &out);
        } else if (strcmp(command.name, "QUERY") == 0) {
            status = ops_query(&engine, &command, &out);
        } else {
            status = ST_SYNTAX;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
        } else {
            int index;
            for (index = 0; index < out.count; ++index) puts(out.lines[index]);
        }
    }
    return 0;
}
