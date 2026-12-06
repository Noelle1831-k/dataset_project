#include "app.h"

static Store vault_store;
static History vault_history;

void dispatch(Store *store, History *history, char **tokens, int count) {
    const char *command = tokens[0];
    if (strcmp(command, "VAULT") == 0) {
        cmd_vault(store, history, tokens, count);
    } else if (strcmp(command, "ADD") == 0) {
        cmd_add(store, history, tokens, count);
    } else if (strcmp(command, "EDIT") == 0) {
        cmd_edit(store, history, tokens, count);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(store, history, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
        } else {
            undo_last(store, history);
        }
    } else if (strcmp(command, "SEARCH") == 0) {
        cmd_search(store, history, tokens, count);
    } else if (strcmp(command, "RANK") == 0) {
        cmd_rank(store, history, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, history, tokens, count);
    } else if (strcmp(command, "GEN") == 0) {
        cmd_gen(store, history, tokens, count);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    char line[1024];
    store_init(&vault_store);
    history_init(&vault_history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR ARG\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        to_upper(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        dispatch(&vault_store, &vault_history, tokens, count);
    }
    return 0;
}
