#include "app.h"

static int is_known(const char *cmd) {
    const char *names[11] = {
        "INIT", "SPAWN", "ENGAGE", "COVER", "STEP", "DESPAWN",
        "UNDO", "LIST", "QUERY", "RANK", "STATS",
    };
    int pos = 0;
    while (pos < 11) {
        if (strcmp(cmd, names[pos]) == 0) {
            return 1;
        }
        pos += 1;
    }
    return 0;
}

void dispatch(App *app, const char *cmd, Tokens *args, char *out) {
    if (strcmp(cmd, "INIT") == 0) {
        cmd_init(app, args, out);
    } else if (strcmp(cmd, "SPAWN") == 0) {
        cmd_spawn(app, args, out);
    } else if (strcmp(cmd, "ENGAGE") == 0) {
        cmd_engage(app, args, out);
    } else if (strcmp(cmd, "COVER") == 0) {
        cmd_cover(app, args, out);
    } else if (strcmp(cmd, "STEP") == 0) {
        cmd_step(app, args, out);
    } else if (strcmp(cmd, "DESPAWN") == 0) {
        cmd_despawn(app, args, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(app, args, out);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(app, args, out);
    } else if (strcmp(cmd, "QUERY") == 0) {
        cmd_query(app, args, out);
    } else if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(app, args, out);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(app, args, out);
    } else {
        strcpy(out, "ERR UNKNOWN_CMD");
    }
}

int main(void) {
    static App app;
    char line[1024];
    char out[OUT_MAX];
    char cmd[MAX_TOKEN];
    Tokens tokens;
    Tokens args;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        token_upper(tokens.tokens[0], cmd, MAX_TOKEN);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        args.count = tokens.count - 1;
        int pos = 0;
        while (pos < args.count) {
            strcpy(args.tokens[pos], tokens.tokens[pos + 1]);
            pos += 1;
        }
        if (!is_known(cmd)) {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        if (strcmp(cmd, "INIT") != 0 && !app.init) {
            printf("ERR NO_INIT\n");
            continue;
        }
        dispatch(&app, cmd, &args, out);
        printf("%s\n", out);
    }
    return 0;
}
