#include "app.h"

void dispatch(Store *store, char **tokens, int ntok)
{
    const char *cmd = tokens[0];
    if (strcmp(cmd, "DEV") == 0) {
        handle_dev(store, tokens, ntok);
    } else if (strcmp(cmd, "FILE") == 0) {
        handle_file(store, tokens, ntok);
    } else if (strcmp(cmd, "OPEN") == 0) {
        handle_open(store, tokens, ntok);
    } else if (strcmp(cmd, "EDIT") == 0) {
        handle_edit(store, tokens, ntok);
    } else if (strcmp(cmd, "COMMIT") == 0) {
        handle_commit(store, tokens, ntok);
    } else if (strcmp(cmd, "UNDO") == 0) {
        undo(store, tokens, ntok);
    } else if (strcmp(cmd, "QUERY") == 0) {
        handle_query(store, tokens, ntok);
    } else if (strcmp(cmd, "FIND") == 0) {
        handle_find(store, tokens, ntok);
    } else if (strcmp(cmd, "REVIEW") == 0) {
        handle_review(store, tokens, ntok);
    } else if (strcmp(cmd, "TOP") == 0) {
        handle_top(store, tokens, ntok);
    } else if (strcmp(cmd, "STATS") == 0) {
        handle_stats(store, tokens, ntok);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void)
{
    Store store;
    char line[8192];
    store_init(&store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntok = tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, tokens, ntok);
    }
    return 0;
}
