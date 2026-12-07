#include "app.h"

int handle_find(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    const char *lang = tokens[1];
    const char *tag = tokens[2];
    if (strcmp(lang, "*") != 0 && !valid_lang(lang)) {
        printf("ERR LANG\n");
        return 0;
    }
    if (strcmp(tag, "*") != 0 && !valid_tag(tag)) {
        printf("ERR TAGS\n");
        return 0;
    }
    int low = 0;
    int high = 0;
    if (!parse_bound_token(tokens[3], &low) ||
        !parse_bound_token(tokens[4], &high) || low > high) {
        printf("ERR RANGE\n");
        return 0;
    }
    print_search(store, lang, tag, low, high);
    return 0;
}

static void handle_add(Store *store, History *history,
    char tokens[][TOKEN_MAX], int count) {
    if (count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!valid_lang(tokens[2])) {
        printf("ERR LANG\n");
        return;
    }
    int size = 0;
    int score = 0;
    if (!parse_size_token(tokens[3], &size)) {
        printf("ERR SIZE\n");
        return;
    }
    if (!parse_score_token(tokens[4], &score)) {
        printf("ERR SCORE\n");
        return;
    }
    char tags[MAX_TAGS][TAG_MAX];
    int tag_count = 0;
    if (!parse_tags_token(tokens[5], tags, &tag_count)) {
        printf("ERR TAGS\n");
        return;
    }
    add_item(store, history, tokens[1], tokens[2], size, score, tags,
        tag_count);
}

static void handle_mod(Store *store, History *history,
    char tokens[][TOKEN_MAX], int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    int size = 0;
    int score = 0;
    if (!parse_size_token(tokens[2], &size)) {
        printf("ERR SIZE\n");
        return;
    }
    if (!parse_score_token(tokens[3], &score)) {
        printf("ERR SCORE\n");
        return;
    }
    char tags[MAX_TAGS][TAG_MAX];
    int tag_count = 0;
    if (!parse_tags_token(tokens[4], tags, &tag_count)) {
        printf("ERR TAGS\n");
        return;
    }
    modify_item(store, history, tokens[1], size, score, tags, tag_count);
}

int dispatch(Store *store, History *history, char tokens[][TOKEN_MAX],
    int count) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        handle_add(store, history, tokens, count);
        return 0;
    }
    if (strcmp(cmd, "MOD") == 0) {
        handle_mod(store, history, tokens, count);
        return 0;
    }
    if (strcmp(cmd, "USE") == 0 || strcmp(cmd, "DROP") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        if (!valid_id(tokens[1])) {
            printf("ERR ID\n");
            return 0;
        }
        if (strcmp(cmd, "USE") == 0) {
            use_item(store, history, tokens[1]);
        } else {
            drop_item(store, history, tokens[1]);
        }
        return 0;
    }
    if (strcmp(cmd, "FIND") == 0) {
        return handle_find(store, tokens, count);
    }
    if (strcmp(cmd, "RANK") == 0) {
        if (count != 3) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        if (strcmp(tokens[1], "*") != 0 && !valid_tag(tokens[1])) {
            printf("ERR TAGS\n");
            return 0;
        }
        int limit = 0;
        if (!parse_k_token(tokens[2], &limit)) {
            printf("ERR K\n");
            return 0;
        }
        print_rank(store, tokens[1], limit);
        return 0;
    }
    if (strcmp(cmd, "STAT") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        print_stats(store);
        return 0;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        char action[8];
        if (!history_undo(history, store, action)) {
            printf("ERR EMPTY\n");
            return 0;
        }
        printf("OK UNDO %s\n", action);
        return 0;
    }
    printf("ERR CMD\n");
    return 0;
}

int run(void) {
    Store store;
    History history;
    store_init(&store);
    memset(&history, 0, sizeof(history));
    char line[512];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}

int main(void) {
    return run();
}
