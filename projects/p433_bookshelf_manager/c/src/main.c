#include "app.h"

static void print_success(char **tokens, const char *code) {
    if (strcmp(code, "OK") != 0) {
        printf("ERR %s\n", code);
        return;
    }
    if (strcmp(tokens[0], "SHELF") == 0) {
        printf("OK SHELF %s\n", tokens[1]);
        return;
    }
    printf("OK %s %s\n", tokens[0], tokens[1]);
}

static bool search_command(Store *store, char **tokens, int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return true;
    }
    const char *scope = tokens[1];
    if (strcmp(scope, "*") != 0 && !valid_name(scope)) {
        printf("ERR ARG\n");
        return true;
    }
    if (strcmp(scope, "*") != 0 && find_shelf(store, scope) == NULL) {
        printf("ERR SHELF\n");
        return true;
    }
    int low = 0;
    if (!parse_uint(tokens[2], 0, 100, &low)) {
        printf("ERR RATING\n");
        return true;
    }
    int high = 0;
    if (!parse_uint(tokens[3], 0, 10000, &high)) {
        printf("ERR PAGES\n");
        return true;
    }
    Book *books[MAX_BOOKS];
    int found = query_collect(store, scope, low, high, books, MAX_BOOKS);
    query_print(books, found);
    return true;
}

static bool report_command(Store *store, char **tokens, int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return true;
    }
    const char *scope = tokens[1];
    if (strcmp(scope, "*") != 0 && !valid_name(scope)) {
        printf("ERR ARG\n");
        return true;
    }
    if (strcmp(scope, "*") != 0 && find_shelf(store, scope) == NULL) {
        printf("ERR SHELF\n");
        return true;
    }
    char report[512];
    analytics_format(store, scope, report, 512);
    printf("%s\n", report);
    return true;
}

int main(void) {
    static Store store;
    static History history;
    store_init(&store);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_words(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "SHELF") == 0) {
            print_success(tokens, create_shelf(&store, &history, tokens, count));
        } else if (strcmp(tokens[0], "ADD") == 0) {
            print_success(tokens, add_book(&store, &history, tokens, count));
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            print_success(tokens, update_book(&store, &history, tokens, count));
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            print_success(tokens, remove_book(&store, &history, tokens, count));
        } else if (strcmp(tokens[0], "SEARCH") == 0) {
            search_command(&store, tokens, count);
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            report_command(&store, tokens, count);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            if (count != 1) {
                printf("ERR ARG\n");
            } else if (history_undo(&history, &store)) {
                printf("OK UNDO\n");
            } else {
                printf("ERR HISTORY\n");
            }
        } else {
            printf("ERR UNKNOWN\n");
        }
    }
    return 0;
}
