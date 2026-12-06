#include "app.h"

static void uppercase(char *text) {
    int index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 32);
        }
        index += 1;
    }
}

int main(void) {
    static Store store;
    static History history;
    char line[8192];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count <= 0) {
            continue;
        }
        uppercase(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        } else if (strcmp(tokens[0], "ADD") == 0) {
            handle_add(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            handle_update(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "DEL") == 0) {
            handle_delete(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            handle_undo(&store, &history, tokens, count);
        } else if (strcmp(tokens[0], "LIST") == 0) {
            handle_list(&store, tokens, count);
        } else if (strcmp(tokens[0], "RANK") == 0) {
            handle_rank(&store, tokens, count);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            handle_stats(&store, tokens, count);
        } else if (strcmp(tokens[0], "PLAN") == 0) {
            handle_plan(&store, tokens, count);
        } else {
            print_error(ERR_SYNTAX);
        }
    }
    return 0;
}
