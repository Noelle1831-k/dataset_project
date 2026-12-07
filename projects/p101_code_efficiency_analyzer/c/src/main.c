#include "app.h"

#include <ctype.h>

static void upper_copy(const char *source, char *target, size_t size)
{
    size_t i = 0;
    while (source[i] != '\0' && i + 1 < size) {
        target[i] = (char)toupper((unsigned char)source[i]);
        i += 1;
    }
    target[i] = '\0';
}

static void dispatch(const Tokens *tokens, Store *store, History *history)
{
    char command[MAX_TOKEN_LEN];
    upper_copy(tokens->tokens[0], command, sizeof(command));
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, history, tokens);
    } else if (strcmp(command, "UPDATE") == 0) {
        cmd_update(store, history, tokens);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(store, history, tokens);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(store, history, tokens);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(store, tokens);
    } else if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, tokens);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, tokens);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void)
{
    Store store;
    History history;
    Tokens tokens;
    char line[1024];
    char command[MAX_TOKEN_LEN];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        upper_copy(tokens.tokens[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&tokens, &store, &history);
    }
    return 0;
}
