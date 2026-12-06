#include "app.h"

static void dispatch_tokens(char tokens[][TOKEN_MAX], int count) {
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return;
        }
        undo_command();
    } else if (strcmp(tokens[0], "LIST_ADD") == 0) {
        handle_list_add(tokens, count);
    } else if (strcmp(tokens[0], "ITEM_ADD") == 0) {
        handle_item_add(tokens, count);
    } else if (strcmp(tokens[0], "ITEM_UPDATE") == 0) {
        handle_item_update(tokens, count);
    } else if (strcmp(tokens[0], "ITEM_REMOVE") == 0) {
        handle_item_remove(tokens, count);
    } else if (strcmp(tokens[0], "CHECK") == 0) {
        handle_check(tokens, count);
    } else if (strcmp(tokens[0], "ROUTE") == 0) {
        handle_route(tokens, count);
    } else if (strcmp(tokens[0], "TOTAL") == 0) {
        handle_total(tokens, count);
    } else if (strcmp(tokens[0], "TOP") == 0) {
        handle_top(tokens, count);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        handle_stats(tokens, count);
    } else if (strcmp(tokens[0], "FILTER") == 0) {
        handle_filter(tokens, count);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    char line[4096];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    int count = 0;
    reset_store();
    reset_history();
    while (fgets(line, sizeof(line), stdin) != NULL) {
        count = split_ws(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (count > MAX_TOKENS) {
            printf("ERR ARG\n");
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch_tokens(tokens, count);
    }
    return 0;
}
