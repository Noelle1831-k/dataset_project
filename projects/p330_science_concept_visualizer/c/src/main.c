#include "app.h"

#define LINE_MAX 1024

static void uppercase(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

char *dispatch(Store *store, History *hist,
               char tokens[][TOKEN_MAX], int count) {
    char verb[TOKEN_MAX];
    strcpy(verb, tokens[0]);
    uppercase(verb);
    if (strcmp(verb, "ADD") == 0) {
        return add_scene(store, hist, tokens + 1, count - 1);
    }
    if (strcmp(verb, "UPD") == 0) {
        return update_scene(store, hist, tokens + 1, count - 1);
    }
    if (strcmp(verb, "DEL") == 0) {
        return delete_scene(store, hist, tokens + 1, count - 1);
    }
    if (strcmp(verb, "UNDO") == 0) {
        return undo_command(store, hist, tokens + 1, count - 1);
    }
    if (strcmp(verb, "LINK") == 0) {
        return link_scenes(store, hist, tokens + 1, count - 1);
    }
    if (strcmp(verb, "QUERY") == 0) {
        return query_scenes(store, tokens + 1, count - 1);
    }
    if (strcmp(verb, "RANK") == 0) {
        return rank_scenes(store, tokens + 1, count - 1);
    }
    if (strcmp(verb, "STATS") == 0) {
        return stats_scenes(store, tokens + 1, count - 1);
    }
    return "ERR BAD_CMD";
}

int main(void) {
    Store *store = (Store *)malloc(sizeof(Store));
    if (store == NULL) {
        return 1;
    }
    store_init(store);
    History hist;
    history_init(&hist);
    if (hist.slots == NULL) {
        free(store);
        return 1;
    }
    char line[LINE_MAX];
    while (fgets(line, LINE_MAX, stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char verb[TOKEN_MAX];
        strcpy(verb, tokens[0]);
        uppercase(verb);
        if (strcmp(verb, "QUIT") == 0 || strcmp(verb, "EOF") == 0) {
            break;
        }
        char *result = dispatch(store, &hist, tokens, count);
        printf("%s\n", result);
    }
    history_free(&hist);
    free(store);
    return 0;
}
