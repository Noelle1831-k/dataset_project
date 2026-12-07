#include "app.h"

void dispatch_command(Armada *state, Tokens *tokens) {
    Args args;
    args.argc = tokens->count - 1;
    for (int i = 0; i < args.argc; i += 1) {
        args.argv[i] = tokens->items[i + 1];
    }
    char name[16];
    if (!parse_class(tokens->items[0], name, sizeof(name))) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(name, "INIT") == 0) {
        cmd_init(state, &args);
        return;
    }
    if (strcmp(name, "BUILD") == 0) {
        cmd_build(state, &args);
        return;
    }
    if (strcmp(name, "UPGRADE") == 0) {
        cmd_upgrade(state, &args);
        return;
    }
    if (strcmp(name, "MOVE") == 0) {
        cmd_move(state, &args);
        return;
    }
    if (strcmp(name, "ENGAGE") == 0) {
        cmd_engage(state, &args);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        if (args.argc != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        char undone[16];
        if (!undo_history(state, undone, sizeof(undone))) {
            printf("ERR EMPTY\n");
            return;
        }
        printf("OK UNDO %s\n", undone);
        return;
    }
    if (strcmp(name, "QUERY") == 0) {
        cmd_query(state, &args);
        return;
    }
    if (strcmp(name, "RANK") == 0) {
        cmd_rank(state, &args);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        cmd_stats(state, &args);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Armada *state = (Armada *)calloc(1, sizeof(Armada));
    if (state == NULL) {
        return 0;
    }
    char buffer[LINE_BUFFER];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        int spilled = 0;
        size_t length = strlen(buffer);
        while (length > 0 && buffer[length - 1] != '\n') {
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                break;
            }
            length = strlen(buffer);
            spilled = 1;
        }
        if (spilled) {
            printf("ERR SYNTAX\n");
            continue;
        }
        Tokens tokens;
        if (!tokenize_line(buffer, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char name[16];
        bool named = parse_class(tokens.items[0], name, sizeof(name));
        if (named && strcmp(name, "QUIT") == 0) {
            break;
        }
        if (!state->ready && !(named && strcmp(name, "INIT") == 0)) {
            printf("ERR INIT\n");
            continue;
        }
        dispatch_command(state, &tokens);
    }
    clear_history(state);
    free(state);
    return 0;
}
