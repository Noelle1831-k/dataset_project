#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OpsEngine engine;
    engine.reg = &registry;
    engine.jrn = &journal;
    char raw[1024];
    char output[OPS_OUT_CAP];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        if (lex_split(raw, &line) != ST_OK) {
            fputs("ERR SYNTAX\n", stdout);
            continue;
        }
        if (line.count == 0) {
            continue;
        }
        const char *command = line.tokens[0];
        if (strcmp(command, "EXIT") == 0 ||
            strcmp(command, "QUIT") == 0) {
            break;
        }
        if (!lex_upper_command(command)) {
            fputs("ERR SYNTAX\n", stdout);
            continue;
        }
        (void)ops_handle(&engine, &line, output, sizeof(output));
        if (output[0] != '\0') {
            fputs(output, stdout);
        }
    }
    jrn_free(&journal);
    return 0;
}
