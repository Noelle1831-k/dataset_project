#include "common.h"

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedCommand parsed;
        lex_parse(line, &parsed);
        if (!parsed.ok) {
            if (parsed.error == ST_EMPTY) {
                continue;
            }
            printf("ERR %s\n", lex_status_code(parsed.error));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        Output out;
        out.count = 0;
        ops_execute(&engine, parsed.command, parsed.args, parsed.argc, &out);
        for (int i = 0; i < out.count; i++) {
            printf("%s\n", out.lines[i]);
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
