#include "common.h"

static void dispatch(Operations *ops, char tokens[][TOKEN_MAX], int count, Response *out) {
    char command[TOKEN_MAX];
    snprintf(command, sizeof(command), "%s", tokens[0]);
    for (size_t i = 0; command[i] != '\0'; i++) {
        command[i] = (char)toupper((unsigned char)command[i]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        out->stop = 1;
    } else if (strcmp(command, "INIT") == 0) {
        ops_init(ops, tokens + 1, count - 1, out);
    } else if (strcmp(command, "DIVE") == 0) {
        ops_dive(ops, tokens + 1, count - 1, out);
    } else if (strcmp(command, "COLLECT") == 0) {
        ops_collect(ops, tokens + 1, count - 1, out);
    } else if (strcmp(command, "SURFACE") == 0) {
        ops_surface(ops, tokens + 1, count - 1, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(ops, tokens + 1, count - 1, out);
    } else if (strcmp(command, "REPORT") == 0) {
        met_report(ops, tokens + 1, count - 1, out);
    } else {
        met_add(out, "ERR CMD %s", command);
    }
}

int main(void) {
    Operations ops;
    Registry registry;
    Journal journal;
    memset(&ops, 0, sizeof(ops));
    ops.state.next_run = 1;
    reg_init(&registry, &ops.state);
    jrn_init(&journal);
    ops.registry = &registry;
    ops.journal = &journal;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[TOKEN_COUNT][TOKEN_MAX];
        int count = lex_tokenize(line, tokens, TOKEN_COUNT);
        if (count == 0) { continue; }
        Response out;
        memset(&out, 0, sizeof(out));
        dispatch(&ops, tokens, count, &out);
        for (int i = 0; i < out.count; i++) { printf("%s\n", out.lines[i]); }
        if (out.stop) { break; }
    }
    jrn_clear(&journal);
    return 0;
}
