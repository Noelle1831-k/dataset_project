#include "app.h"

void dispatch(Store *st, char *tokens[], int n) {
    char command[CAT_LEN];
    command_of(tokens[0], command, sizeof(command));
    if (strcmp(command, "SOURCE") == 0) {
        if (n != 4) {
            printf("ERR SYNTAX\n");
            return;
        }
        const char *error = apply_source(st, tokens[1], tokens[2], tokens[3]);
        if (error != NULL) {
            printf("%s\n", error);
            return;
        }
        printf("OK SOURCE %s\n", tokens[1]);
        return;
    }
    if (strcmp(command, "TARGET") == 0) {
        if (n != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        const char *error = apply_target(st, tokens[1], tokens[2]);
        if (error != NULL) {
            printf("%s\n", error);
            return;
        }
        printf("OK TARGET %s\n", tokens[1]);
        return;
    }
    if (strcmp(command, "BOOK") == 0) {
        if (n != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        const char *error = apply_book(st, tokens[1], tokens[2]);
        if (error != NULL) {
            printf("%s\n", error);
            return;
        }
        printf("OK BOOK %s\n", tokens[1]);
        return;
    }
    if (strcmp(command, "UNBOOK") == 0) {
        if (n != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        const char *error = apply_unbook(st, tokens[1], tokens[2]);
        if (error != NULL) {
            printf("%s\n", error);
            return;
        }
        printf("OK UNBOOK %s\n", tokens[1]);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (n != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        char op[KIND_LEN];
        char id[MAX_ID_LEN + 1];
        if (!history_undo(st, op, id)) {
            printf("ERR STATE\n");
            return;
        }
        printf("OK UNDO %s %s\n", op, id);
        return;
    }
    if (strcmp(command, "GET") == 0) {
        if (n != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        show_lines(st, tokens[1]);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        if (n > 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (n == 2) {
            filter_lines(st, tokens[1]);
        } else {
            list_lines(st, "", false);
        }
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        if (n != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        top_lines(st, tokens[1]);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (n != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        stats_lines(st);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    static Store store;
    store_init(&store);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int n = split_line(line, tokens, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        char command[CAT_LEN];
        command_of(tokens[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            if (n == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        dispatch(&store, tokens, n);
    }
    return 0;
}
