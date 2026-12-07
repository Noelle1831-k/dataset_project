#include "app.h"

static void upper_command(const char *token, char *out) {
    int i = 0;
    while (token[i] != '\0' && i < 15) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 'a' + 'A');
        } else {
            out[i] = ch;
        }
        i += 1;
    }
    out[i] = '\0';
}

static int dispatch(Engine *engine, char **tokens, int count, Output *out, char *err) {
    char command[16];
    upper_command(tokens[0], command);
    if (strcmp(command, "CAR") == 0) {
        return cmd_car(engine, tokens, count, out, err);
    }
    if (strcmp(command, "TRACK") == 0) {
        return cmd_track(engine, tokens, count, out, err);
    }
    if (strcmp(command, "RUN") == 0) {
        return cmd_run(engine, tokens, count, out, err);
    }
    if (strcmp(command, "UNDO") == 0) {
        return cmd_undo(engine, tokens, count, out, err);
    }
    if (strcmp(command, "TOP") == 0) {
        return cmd_top(engine, tokens, count, out, err);
    }
    if (strcmp(command, "LIST") == 0) {
        return cmd_list(engine, tokens, count, out, err);
    }
    if (strcmp(command, "STATS") == 0) {
        return cmd_stats(engine, tokens, count, out, err);
    }
    if (strcmp(command, "STATE") == 0) {
        return cmd_state(engine, tokens, count, out, err);
    }
    if (strcmp(command, "QUIT") == 0) {
        if (count > 1) {
            strcpy(err, "EXTRA_ARGS");
            return CMD_ERR;
        }
        return CMD_QUIT;
    }
    strcpy(err, "UNKNOWN");
    return CMD_ERR;
}

int main(void) {
    static Engine engine;
    static Output out;
    store_init(&engine);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = cli_split(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char err[24];
        err[0] = '\0';
        int status = dispatch(&engine, tokens, count, &out, err);
        if (status == CMD_ERR) {
            printf("ERR %s\n", err);
            continue;
        }
        if (status == CMD_QUIT) {
            break;
        }
        for (int i = 0; i < out.count; i += 1) {
            fputs(out.lines[i], stdout);
            fputc('\n', stdout);
        }
    }
    return 0;
}
