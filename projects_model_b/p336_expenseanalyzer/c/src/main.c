#include "common.h"

int main(void) {
    OperationEngine engine;
    char line[4096];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command;
        StatusCode status;
        if (!lex_decode(line, &command)) {
            continue;
        }
        if (strcmp(command.command, "EXIT") == 0 ||
            strcmp(command.command, "QUIT") == 0) {
            if (command.argc > 0) {
                printf("ERR ARGS\n");
                continue;
            }
            break;
        }
        status = ops_execute(&engine, &command, stdout);
        (void)status;
    }
    ops_free(&engine);
    return 0;
}
