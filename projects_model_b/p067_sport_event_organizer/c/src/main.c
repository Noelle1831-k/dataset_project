#include "common.h"

static void app_emit(const OpsOut *out) {
    for (size_t index = 0; index < out->n_lines; index += 1) {
        printf("%s\n", out->lines[index]);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    Ops ops;
    char buffer[LEX_LINE_BUF];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&ops, &registry, &journal);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        LexLine line;
        OpsOut out;
        int parsed = lex_parse(buffer, &line);
        if (parsed == 0) {
            continue;
        }
        if (parsed < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 ||
            strcmp(line.command, "QUIT") == 0) {
            break;
        }
        ops_execute(&ops, &line, &out);
        app_emit(&out);
    }
    jrn_free(&journal);
    return 0;
}
