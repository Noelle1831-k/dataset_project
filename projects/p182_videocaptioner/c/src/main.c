#include "app.h"

static void dispatch(Store *st, const char *cmd, const char *rest) {
    if (strcmp(cmd, "VIDEO") == 0) {
        handle_video(st, rest);
        return;
    }
    if (strcmp(cmd, "CAP") == 0) {
        handle_cap(st, rest);
        return;
    }
    if (strcmp(cmd, "DROP") == 0) {
        handle_drop(st, rest);
        return;
    }
    if (strcmp(cmd, "STYLE") == 0) {
        handle_style(st, rest);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        handle_list(st, rest);
        return;
    }
    if (strcmp(cmd, "FIND") == 0) {
        handle_find(st, rest);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        handle_rank(st, rest);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        handle_stats(st, rest);
        return;
    }
    if (strcmp(cmd, "EXPORT") == 0) {
        handle_export(st, rest);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(st);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    static Store st;
    char buffer[MAX_LINE];
    store_init(&st);
    while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
        char work[MAX_LINE];
        char rest[MAX_LINE];
        char cmd[MAX_NAME + 1];
        char *words[8];
        char *remainder = NULL;
        char *line = trim_line(buffer);
        int count = 0;
        int index = 0;
        if (*line == '\0') {
            continue;
        }
        strcpy(work, line);
        count = split_tokens(work, words, 8);
        if (count == 0) {
            continue;
        }
        strcpy(cmd, words[0]);
        for (index = 0; cmd[index] != '\0'; index += 1) {
            cmd[index] = (char)toupper((unsigned char)cmd[index]);
        }
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        remainder = token_rest(line, 1);
        strcpy(rest, remainder);
        dispatch(&st, cmd, rest);
    }
    return 0;
}
