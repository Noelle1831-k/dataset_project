#include "app.h"

int main(void) {
    Store store;
    store_init(&store);
    char line[LINE_LEN];
    while (fgets(line, LINE_LEN, stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        char out[TEXT_LEN];
        if (strcmp(tokens[0], "INIT") == 0) {
            cmd_init(tokens, count, &store, out);
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "CAR") == 0) {
            cmd_car(tokens, count, &store, out);
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "SELECT") == 0) {
            cmd_select(tokens, count, &store, out);
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "DRIFT") == 0) {
            cmd_drift(tokens, count, &store, out);
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            cmd_undo(tokens, count, &store, out);
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "QUERY") == 0) {
            cmd_query(tokens, count, &store);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            cmd_stats(tokens, count, &store);
        } else {
            printf("ERR UNKNOWN_CMD\n");
        }
    }
    return 0;
}
