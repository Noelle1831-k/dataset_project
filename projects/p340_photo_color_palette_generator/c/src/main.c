#include "app.h"

static void dispatch(Store *state, const Command *cmd, Lines *out) {
    if (strcmp(cmd->verb, "IMG") == 0) {
        cmd_img(state, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "SET") == 0) {
        cmd_set(state, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "SHADE") == 0) {
        cmd_shade(state, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "UNDO") == 0) {
        cmd_undo(state, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "PALETTE") == 0) {
        cmd_palette(state, cmd, out, false);
        return;
    }
    if (strcmp(cmd->verb, "COMP") == 0) {
        cmd_palette(state, cmd, out, true);
        return;
    }
    if (strcmp(cmd->verb, "STATS") == 0) {
        cmd_stats(state, cmd, out);
        return;
    }
    lines_addf(out, "ERR SYNTAX");
}

int main(void) {
    Store *state = store_new();
    if (state == NULL) {
        return 1;
    }
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command cmd;
        if (!command_parse(line, &cmd)) {
            continue;
        }
        if (strcmp(cmd.verb, "QUIT") == 0 || strcmp(cmd.verb, "EOF") == 0) {
            break;
        }
        Lines out;
        out.count = 0;
        dispatch(state, &cmd, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.text[i]);
        }
    }
    store_free(state);
    return 0;
}
