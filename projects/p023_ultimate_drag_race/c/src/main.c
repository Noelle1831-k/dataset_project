#include "app.h"

static void handle_undo(App *app, const Tokens *args, Output *out) {
    if (args->count != 0) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    char label[MAX_ID_LEN + 1];
    if (!undo_last(app, label)) {
        out_add(out, "ERR NO_UNDO");
        return;
    }
    out_add(out, "OK UNDO %s", label);
}

void dispatch(App *app, const Tokens *tokens, Output *out) {
    char cmd[MAX_TOKEN_LEN + 1];
    upper_command(tokens->items[0], cmd);
    Tokens args;
    copy_args(tokens, &args);
    if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(app, &args, out);
        return;
    }
    if (strcmp(cmd, "STATE") == 0) {
        do_state(app, &args, out);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        do_rank(app, &args, out);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        do_stats(app, &args, out);
        return;
    }
    int known = strcmp(cmd, "INIT") == 0 || strcmp(cmd, "CAR") == 0 ||
                strcmp(cmd, "RACE") == 0 || strcmp(cmd, "STEP") == 0 ||
                strcmp(cmd, "NITRO") == 0;
    if (!known) {
        out_add(out, "ERR UNKNOWN");
        return;
    }
    push_snapshot(app, cmd);
    if (strcmp(cmd, "INIT") == 0) {
        do_init(app, &args, out);
    } else if (strcmp(cmd, "CAR") == 0) {
        do_car(app, &args, out);
    } else if (strcmp(cmd, "RACE") == 0) {
        do_race(app, &args, out);
    } else if (strcmp(cmd, "STEP") == 0) {
        do_step(app, &args, out);
    } else {
        do_nitro(app, &args, out);
    }
    int failed = out->count > 0 && strncmp(out->lines[0], "ERR", 3) == 0;
    if (failed) {
        drop_snapshot(app);
    }
}

int main(void) {
    static App app;
    engine_init(&app.engine);
    app.history_count = 0;
    char line[MAX_LINE_LEN * 4];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (split_tokens(line, &tokens) == 0) {
            continue;
        }
        char cmd[MAX_TOKEN_LEN + 1];
        upper_command(tokens.items[0], cmd);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        Output out;
        out_reset(&out);
        dispatch(&app, &tokens, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
