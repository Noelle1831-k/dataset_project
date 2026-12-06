#include "app.h"

int main(void) {
    Store st;
    store_init(&st);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank_line(line)) {
            continue;
        }
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        if (dispatch_mutation(&st, &tokens)) {
            continue;
        }
        if (strcmp(tokens.items[0], "LIST") == 0) {
            handle_list(&st, &tokens);
        } else if (strcmp(tokens.items[0], "RANK") == 0) {
            handle_rank(&st, &tokens);
        } else if (strcmp(tokens.items[0], "STATS") == 0) {
            handle_stats(&st, &tokens);
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
