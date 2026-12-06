#include "app.h"

static void run_query(Store *store, char **tokens, int count) {
    if (count < 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(tokens[1], "NOTE") == 0) {
        int id = 0;
        if (count != 3) {
            printf("ERR SYNTAX\n");
        } else if (!parse_id(tokens[2], &id)) {
            printf("ERR ID\n");
        } else {
            query_note(store, id);
        }
        return;
    }
    if (strcmp(tokens[1], "LIST") == 0) {
        if (count != 3) {
            printf("ERR SYNTAX\n");
        } else if (strcmp(tokens[2], "*") != 0 && !valid_text(tokens[2])) {
            printf("ERR TAG\n");
        } else {
            query_list(store, tokens[2]);
        }
        return;
    }
    if (strcmp(tokens[1], "RANK") == 0) {
        int limit = 0;
        if (count != 3) {
            printf("ERR SYNTAX\n");
        } else if (!parse_positive(tokens[2], &limit)) {
            printf("ERR RANGE\n");
        } else {
            query_rank(store, limit);
        }
        return;
    }
    if (strcmp(tokens[1], "PATH") == 0) {
        int first = 0;
        int second = 0;
        if (count != 4) {
            printf("ERR SYNTAX\n");
        } else if (!parse_id(tokens[2], &first) || !parse_id(tokens[3], &second)) {
            printf("ERR ID\n");
        } else {
            query_path(store, first, second);
        }
        return;
    }
    if (strcmp(tokens[1], "SUGGEST") == 0) {
        int id = 0;
        int limit = 0;
        if (count != 4) {
            printf("ERR SYNTAX\n");
        } else if (!parse_id(tokens[2], &id)) {
            printf("ERR ID\n");
        } else if (!parse_positive(tokens[3], &limit)) {
            printf("ERR RANGE\n");
        } else {
            query_suggest(store, id, limit);
        }
        return;
    }
    if (strcmp(tokens[1], "STATS") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
        } else {
            query_stats(store);
        }
        return;
    }
    printf("ERR UNKNOWN\n");
}

static void dispatch(Store *store, History *history, char **tokens, int count) {
    if (strcmp(tokens[0], "ADD") == 0 || strcmp(tokens[0], "UPDATE") == 0) {
        int id = 0;
        int score = 0;
        char title[MAX_TEXT + 1];
        char tag[MAX_TEXT + 1];
        const char *error = NULL;
        if (count != 5) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_note_fields(&tokens[1], &id, title, tag, &score, &error)) {
            printf("%s\n", error);
            return;
        }
        if (strcmp(tokens[0], "ADD") == 0) {
            add_note(store, history, id, title, tag, score);
        } else {
            update_note(store, history, id, title, tag, score);
        }
        return;
    }
    if (strcmp(tokens[0], "DELETE") == 0) {
        int id = 0;
        if (count != 2) {
            printf("ERR SYNTAX\n");
        } else if (!parse_id(tokens[1], &id)) {
            printf("ERR ID\n");
        } else {
            delete_note(store, history, id);
        }
        return;
    }
    if (strcmp(tokens[0], "LINK") == 0 || strcmp(tokens[0], "UNLINK") == 0) {
        int first = 0;
        int second = 0;
        if (count != 3) {
            printf("ERR SYNTAX\n");
        } else if (!parse_id(tokens[1], &first) || !parse_id(tokens[2], &second)) {
            printf("ERR ID\n");
        } else if (strcmp(tokens[0], "LINK") == 0) {
            link_notes(store, history, first, second);
        } else {
            unlink_notes(store, history, first, second);
        }
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
        } else {
            undo(store, history);
        }
        return;
    }
    if (strcmp(tokens[0], "QUERY") == 0) {
        run_query(store, tokens, count);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    static Store store;
    static History history;
    char line[4096];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_tokens(line, tokens, MAX_TOKENS);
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
        dispatch(&store, &history, tokens, count);
    }
    return 0;
}
