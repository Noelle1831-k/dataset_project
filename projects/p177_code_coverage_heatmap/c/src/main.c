#include "app.h"

#include <ctype.h>

static void dispatch(Store *store, Journal *journal, const char *command, char (*tokens)[TOKEN_MAX], int argc) {
    if (strcmp(command, "ADD") == 0) {
        handle_add(store, journal, tokens, argc);
    } else if (strcmp(command, "UPD") == 0) {
        handle_upd(store, journal, tokens, argc);
    } else if (strcmp(command, "DEL") == 0) {
        handle_del(store, journal, tokens, argc);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(store, tokens, argc);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(store, tokens, argc);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(store, tokens, argc);
    } else if (strcmp(command, "HEAT") == 0) {
        handle_heat(store, tokens, argc);
    } else if (strcmp(command, "UNDO") == 0) {
        if (!expect_args(argc, 1, 1)) {
            printf("ERR SYNTAX\n");
            return;
        }
        long long count = parse_positive(tokens[0]);
        if (count < 0) {
            printf("ERR ARG\n");
            return;
        }
        int applied = undo_last(store, journal, count);
        printf("OK UNDO %d\n", applied);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    static Store store;
    static Journal journal;
    char line[4096];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_tokens(line, tokens);
        if (count == 0) {
            continue;
        }
        char command[TOKEN_MAX];
        size_t length = strlen(tokens[0]);
        if (length >= TOKEN_MAX) {
            length = TOKEN_MAX - 1;
        }
        for (size_t i = 0; i < length; ++i) {
            command[i] = (char)toupper((unsigned char)tokens[0][i]);
        }
        command[length] = '\0';
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &journal, command, tokens + 1, count - 1);
    }
    return 0;
}
