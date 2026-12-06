#include "app.h"

static const char *KNOWN_VERBS[] = {
    "LAYER", "CROP", "RESIZE", "ROTATE", "ADJUST", "ANNOTATE", "FILTER",
    "UNDO", "SHOW", "QUERY", "RANK", "STATS"
};

static bool is_known_verb(const char *verb) {
    int total = (int)(sizeof(KNOWN_VERBS) / sizeof(KNOWN_VERBS[0]));
    for (int i = 0; i < total; ++i) {
        if (strcmp(verb, KNOWN_VERBS[i]) == 0) {
            return true;
        }
    }
    return false;
}

static const char *dispatch(Store *store, History *history, char **tokens, int n) {
    const char *verb = tokens[0];
    if (strcmp(verb, "SHOW") == 0 && n == 2) {
        Layer *layer = store_find(store, tokens[1]);
        if (layer == NULL) {
            return "NOENT";
        }
        show_print(layer);
        return NULL;
    }
    if (strcmp(verb, "QUERY") == 0 && n == 3) {
        query_print(store, tokens[1], tokens[2]);
        return NULL;
    }
    if (strcmp(verb, "RANK") == 0 && n == 2) {
        long long k = 0;
        if (!parse_int(tokens[1], &k)) {
            return "BADARGS";
        }
        rank_print(store, k);
        return NULL;
    }
    if (strcmp(verb, "STATS") == 0 && n == 1) {
        stats_print(store);
        return NULL;
    }
    if (strcmp(verb, "UNDO") == 0 && n == 1) {
        if (!history_undo(history)) {
            return "EMPTY";
        }
        return NULL;
    }
    if (strcmp(verb, "LAYER") == 0 && n == 4) {
        history_push(history);
        const char *err = make_layer(store, tokens[1], tokens[2], tokens[3]);
        if (err != NULL) {
            history_drop(history);
        }
        return err;
    }
    if (strcmp(verb, "CROP") == 0 && n == 6) {
        history_push(history);
        const char *err = crop_layer(store, tokens[1], tokens[2], tokens[3], tokens[4], tokens[5]);
        if (err != NULL) {
            history_drop(history);
        }
        return err;
    }
    if (strcmp(verb, "RESIZE") == 0 && n == 4) {
        history_push(history);
        const char *err = resize_layer(store, tokens[1], tokens[2], tokens[3]);
        if (err != NULL) {
            history_drop(history);
        }
        return err;
    }
    if (strcmp(verb, "ROTATE") == 0 && n == 3) {
        history_push(history);
        const char *err = rotate_layer(store, tokens[1], tokens[2]);
        if (err != NULL) {
            history_drop(history);
        }
        return err;
    }
    if (strcmp(verb, "ADJUST") == 0 && n == 4) {
        history_push(history);
        const char *err = adjust_layer(store, tokens[1], tokens[2], tokens[3]);
        if (err != NULL) {
            history_drop(history);
        }
        return err;
    }
    if (strcmp(verb, "ANNOTATE") == 0 && n == 5) {
        history_push(history);
        const char *err = annotate_layer(store, tokens[1], tokens[2], tokens[3], tokens[4]);
        if (err != NULL) {
            history_drop(history);
        }
        return err;
    }
    if (strcmp(verb, "FILTER") == 0 && n == 3) {
        history_push(history);
        const char *err = apply_filter(store, tokens[1], tokens[2]);
        if (err != NULL) {
            history_drop(history);
        }
        return err;
    }
    if (is_known_verb(verb)) {
        return "BADARGS";
    }
    return "UNKNOWN";
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history, &store);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[GFX_MAX_TOKENS];
        int n = tokenize(line, tokens, GFX_MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if ((strcmp(tokens[0], "EOF") == 0 || strcmp(tokens[0], "QUIT") == 0) && n == 1) {
            break;
        }
        const char *err = dispatch(&store, &history, tokens, n);
        if (err != NULL) {
            printf("ERR %s\n", err);
        }
    }
    history_free(&history);
    store_reset(&store);
    return 0;
}
