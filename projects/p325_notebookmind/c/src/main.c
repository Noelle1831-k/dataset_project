#include "app.h"

static bool known_field(const char *field) {
    return strcmp(field, "page") == 0 || strcmp(field, "kind") == 0
        || strcmp(field, "color") == 0 || strcmp(field, "label") == 0
        || strcmp(field, "weight") == 0;
}

void dispatch(Store *store, const char *command, char *tokens[], int count) {
    if (strcmp(command, "CREATE") == 0) {
        int idea_id;
        int page;
        int weight;
        if (count != 6) {
            printf("ERR ARG\n");
            return;
        }
        idea_id = parse_int(tokens[0], 1, 9999);
        if (idea_id < 0) {
            printf("ERR ARG\n");
            return;
        }
        if (!validate_idea(tokens[1], tokens[2], tokens[3], tokens[4], tokens[5])) {
            printf("ERR ARG\n");
            return;
        }
        page = parse_int(tokens[1], 1, 999);
        weight = parse_int(tokens[5], 1, 100);
        printf("%s\n", do_create(store, idea_id, page, tokens[2], tokens[3],
                                 tokens[4], weight));
    } else if (strcmp(command, "UPDATE") == 0) {
        int idea_id;
        if (count != 3) {
            printf("ERR ARG\n");
            return;
        }
        idea_id = parse_int(tokens[0], 1, 9999);
        if (idea_id < 0) {
            printf("ERR ARG\n");
            return;
        }
        if (!known_field(tokens[1])) {
            printf("ERR FIELD\n");
            return;
        }
        if (!validate_field(tokens[1], tokens[2])) {
            printf("ERR ARG\n");
            return;
        }
        printf("%s\n", do_update(store, idea_id, tokens[1], tokens[2]));
    } else if (strcmp(command, "DELETE") == 0) {
        int idea_id;
        if (count != 1) {
            printf("ERR ARG\n");
            return;
        }
        idea_id = parse_int(tokens[0], 1, 9999);
        if (idea_id < 0) {
            printf("ERR ARG\n");
            return;
        }
        printf("%s\n", do_delete(store, idea_id));
    } else if (strcmp(command, "LINK") == 0) {
        int left;
        int right;
        int strength;
        if (count != 3) {
            printf("ERR ARG\n");
            return;
        }
        left = parse_int(tokens[0], 1, 9999);
        right = parse_int(tokens[1], 1, 9999);
        strength = parse_int(tokens[2], 1, 9);
        if (left < 0 || right < 0 || strength < 0) {
            printf("ERR ARG\n");
            return;
        }
        printf("%s\n", do_link(store, left, right, strength));
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 0) {
            printf("ERR ARG\n");
            return;
        }
        printf("%s\n", undo_last(store));
    } else if (strcmp(command, "RANK") == 0) {
        int page;
        int limit;
        if (count != 3) {
            printf("ERR ARG\n");
            return;
        }
        page = parse_int(tokens[0], 1, 999);
        limit = parse_int(tokens[1], 1, 50);
        if (page < 0 || limit < 0) {
            printf("ERR ARG\n");
            return;
        }
        if (strcmp(tokens[2], "*") != 0 && !valid_kind(tokens[2])) {
            printf("ERR ARG\n");
            return;
        }
        print_rank(store, page, limit, tokens[2]);
    } else if (strcmp(command, "FIND") == 0) {
        int page;
        if (count != 2) {
            printf("ERR ARG\n");
            return;
        }
        page = parse_int(tokens[0], 1, 999);
        if (page < 0 || !is_token(tokens[1])) {
            printf("ERR ARG\n");
            return;
        }
        print_find(store, page, tokens[1]);
    } else if (strcmp(command, "STATS") == 0) {
        int page = 0;
        if (count != 1) {
            printf("ERR ARG\n");
            return;
        }
        if (strcmp(tokens[0], "*") != 0) {
            page = parse_int(tokens[0], 1, 999);
            if (page < 0) {
                printf("ERR ARG\n");
                return;
            }
        }
        print_stats(store, page);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Store store;
    char line[1024];
    store_init(&store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[32];
        char *tokens[TOKEN_CAP];
        int count = split_line(line, command, tokens, TOKEN_CAP);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (command[0] == '\0') {
            continue;
        }
        dispatch(&store, command, tokens, count);
    }
    return 0;
}
