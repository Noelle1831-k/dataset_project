#include "app.h"

static AppState g_state;

static void dispatch(const Tokens *args, Lines *out) {
    const char *name = args->tokens[0];
    if (strcmp(name, "EX") == 0) {
        cmd_ex(&g_state, args, out);
    } else if (strcmp(name, "USR") == 0) {
        cmd_usr(&g_state, args, out);
    } else if (strcmp(name, "PLAN") == 0) {
        cmd_plan(&g_state, args, out);
    } else if (strcmp(name, "LOG") == 0) {
        cmd_log(&g_state, args, out);
    } else if (strcmp(name, "DEL") == 0) {
        cmd_del(&g_state, args, out);
    } else if (strcmp(name, "UNDO") == 0) {
        cmd_undo(&g_state, args, out);
    } else if (strcmp(name, "FIND") == 0) {
        cmd_find(&g_state, args, out);
    } else if (strcmp(name, "STAT") == 0) {
        cmd_stat(&g_state, args, out);
    } else {
        lines_add(out, "ERR CMD");
    }
}

int main(void) {
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens args;
        tokenize_line(line, &args);
        if (args.count == 0) {
            continue;
        }
        if (strcmp(args.tokens[0], "QUIT") == 0) {
            break;
        }
        Lines out;
        lines_reset(&out);
        dispatch(&args, &out);
        for (int i = 0; i < out.count; ++i) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
