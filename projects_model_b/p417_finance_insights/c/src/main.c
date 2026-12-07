#include "common.h"

static void handle_line(Engine *engine, Line *line) {
    char *argv[MAX_TOKENS];
    int count = line->argc;
    if (count > MAX_TOKENS) count = MAX_TOKENS;
    for (int i = 0; i < count; i++) argv[i] = line->args[i];
    ops_dispatch(engine, line->command, line->argc, argv);
}

int main(void) {
    static Registry registry;
    static Journal journal;
    Engine engine = { &registry, &journal };
    char text[MAX_TOKEN * MAX_TOKENS * 4];
    while (fgets(text, (int)sizeof(text), stdin) != NULL) {
        Line line;
        if (!lex_tokenize(text, &line)) continue;
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            if (line.argc > 0) printf("ERR SYNTAX\n");
            break;
        }
        handle_line(&engine, &line);
    }
    return 0;
}
