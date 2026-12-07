#include "app.h"

static void dispatch(App *app, int argc, char **argv, char *out, size_t cap) {
    const char *cmd = argv[0];
    if (strcmp(cmd, "INIT") == 0) {
        cmd_init(app, argc, argv, out, cap);
    } else if (strcmp(cmd, "LAYER") == 0) {
        cmd_layer(app, argc, argv, out, cap);
    } else if (strcmp(cmd, "ELEM") == 0) {
        cmd_elem(app, argc, argv, out, cap);
    } else if (strcmp(cmd, "MOVE") == 0) {
        cmd_move(app, argc, argv, out, cap);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(app, argc, argv, out, cap);
    } else if (strcmp(cmd, "RANK") == 0) {
        handle_rank(app, argc, argv, out, cap);
    } else if (strcmp(cmd, "REPORT") == 0) {
        handle_report(app, argc, argv, out, cap);
    } else if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(app, argc, argv, out, cap);
    } else {
        snprintf(out, cap, "ERR SYNTAX\n");
    }
}

int main(void) {
    static App app;
    memset(&app, 0, sizeof(app));
    char line[16384];
    char *tokens[MAX_TOKENS];
    char out[8192];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int argc = tokenize(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        dispatch(&app, argc, tokens, out, sizeof(out));
        fputs(out, stdout);
    }
    return 0;
}
