#include "common.h"

static void emit_error(LineBuf *out, const Error *err) {
    char line[160];
    if (err->detail[0] == '\0') {
        snprintf(line, sizeof(line), "ERR %s", err->code);
    } else {
        snprintf(line, sizeof(line), "ERR %s %s", err->code, err->detail);
    }
    lb_push(out, line);
}

int main(void) {
    Registry registry;
    Journal journal;
    OpsEngine engine;
    LineBuf out;
    char line[4096];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    lb_init(&out);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command cmd;
        Error err;
        if (!lex_parse_line(line, &cmd, &err)) {
            emit_error(&out, &err);
            continue;
        }
        if (!cmd.present) {
            continue;
        }
        if (strcmp(cmd.verb, "EXIT") == 0 || strcmp(cmd.verb, "QUIT") == 0) {
            break;
        }
        if (!ops_dispatch(&engine, &cmd, &out, &err)) {
            emit_error(&out, &err);
        }
    }
    for (int i = 0; i < out.count; ++i) {
        printf("%s\n", out.items[i]);
    }
    lb_free(&out);
    for (int i = 0; i < registry.count; ++i) {
        dom_clip_free(&registry.items[i]);
    }
    return 0;
}
