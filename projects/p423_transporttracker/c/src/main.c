/* stdin-to-stdout command dispatcher for TransportTracker. */

#include "app.h"

void dispatch(Tokens *tokens, Store *store, History *history)
{
    const char *command = tokens->items[0];
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, history, tokens);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        cmd_update(store, history, tokens);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        cmd_delete(store, history, tokens);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, tokens);
        return;
    }
    if (strcmp(command, "TRIP") == 0) {
        cmd_trip(store, tokens);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (tokens->count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_stats(store);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (tokens->count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        cmd_undo(store, history);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void)
{
    char buffer[2048];
    Tokens tokens;
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        tokens_split(buffer, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            if (tokens.count == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        dispatch(&tokens, &store, &history);
    }
    return 0;
}
