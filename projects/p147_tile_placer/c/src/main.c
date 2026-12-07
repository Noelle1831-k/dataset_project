#include "app.h"

int dispatch(Store *st, char **tokens, int count, char *out) {
    char command[TOKEN_LEN];
    size_t len = strlen(tokens[0]);
    if (len >= TOKEN_LEN) {
        len = TOKEN_LEN - 1;
    }
    for (size_t i = 0; i < len; i += 1) {
        command[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    command[len] = '\0';
    char **args = tokens + 1;
    int argc = count - 1;
    if (strcmp(command, "INIT") == 0) {
        store_cmd_init(st, args, argc, out);
        return 0;
    }
    if (strcmp(command, "QUIT") == 0) {
        return 1;
    }
    if (st->n_players == 0) {
        strcpy(out, "ERR NO_INIT");
        return 0;
    }
    if (strcmp(command, "PLACE") == 0) {
        cmd_place(st, args, argc, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        cmd_remove(st, args, argc, out);
    } else if (strcmp(command, "PATTERN") == 0) {
        cmd_pattern(st, args, argc, out);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(st, args, argc, out);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(st, args, argc, out);
    } else if (strcmp(command, "RANK") == 0) {
        cmd_rank(st, args, argc, out);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(st, args, argc, out);
    } else if (strcmp(command, "STATE") == 0) {
        cmd_state(st, args, argc, out);
    } else {
        strcpy(out, "ERR UNKNOWN_CMD");
    }
    return 0;
}

int main(void) {
    Store st;
    store_reset(&st, 0);
    char line[8192];
    char out[OUT_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = tokenize(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        out[0] = '\0';
        int status = dispatch(&st, tokens, count, out);
        if (status == 1) {
            break;
        }
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    return 0;
}
