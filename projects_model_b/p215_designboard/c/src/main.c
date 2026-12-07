#include "common.h"

#define LINE_BUFFER 4096

static void stdout_sink(const char *line, void *ctx) {
    (void)ctx;
    printf("%s\n", line);
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[LINE_BUFFER];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        const size_t len = strlen(line);
        if (len == sizeof(line) - 1 && line[len - 1] != '\n') {
            int ch = 0;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
                ch = 0;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        Command command;
        const StatusCode status = lex_tokenize(line, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (command.cmd[0] == '\0') {
            continue;
        }
        if (strcmp(command.cmd, "EXIT") == 0 || strcmp(command.cmd, "QUIT") == 0) {
            break;
        }
        const StatusCode executed = ops_execute(&engine, &command, stdout_sink, NULL);
        if (executed != ST_OK) {
            printf("ERR %s\n", lex_status_name(executed));
        }
    }
    ops_free(&engine);
    return 0;
}
