#include "app.h"

static void upper_copy(char *dst, const char *src) {
    int i = 0;
    while (src[i] != '\0' && i < TOKEN_MAX - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 'a' + 'A');
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

void do_undo(Store *store, History *history, char **args, int argc, char *out) {
    long long count = 0;
    char field[48];
    if (argc != 1) {
        set_err(out, "BADARGS");
        return;
    }
    if (!parse_uint(args[0], &count) || count < 1 || count > 100) {
        set_err(out, "RANGE");
        return;
    }
    if (!history_can_undo(history, (int)count)) {
        set_err(out, "STACK");
        return;
    }
    int done = history_undo(history, store, (int)count);
    set_ok(out, "UNDO");
    snprintf(field, sizeof(field), "%d", done);
    append_field(out, field);
    snprintf(field, sizeof(field), "%d", history_depth(history));
    append_field(out, field);
}

void dispatch(Store *store, History *history, char **tokens, int argc, char *out) {
    char name[TOKEN_MAX];
    char **args = tokens + 1;
    int argCount = argc - 1;
    upper_copy(name, tokens[0]);
    if (strcmp(name, "LAYER") == 0) {
        do_layer(store, history, args, argCount, out);
    } else if (strcmp(name, "SET") == 0) {
        do_set(store, history, args, argCount, out);
    } else if (strcmp(name, "FILL") == 0) {
        do_fill(store, history, args, argCount, out);
    } else if (strcmp(name, "NOISE") == 0) {
        do_noise(store, history, args, argCount, out);
    } else if (strcmp(name, "BLEND") == 0) {
        do_blend(store, history, args, argCount, out);
    } else if (strcmp(name, "TILE") == 0) {
        do_tile(store, history, args, argCount, out);
    } else if (strcmp(name, "UNDO") == 0) {
        do_undo(store, history, args, argCount, out);
    } else if (strcmp(name, "STATS") == 0) {
        if (argCount == 0) {
            global_line(store, out);
        } else if (argCount != 1) {
            set_err(out, "BADARGS");
        } else {
            Layer *layer = store_find(store, args[0]);
            if (layer == NULL) {
                set_err(out, "NOENT");
            } else {
                stats_line(layer, out);
            }
        }
    } else if (strcmp(name, "HIST") == 0) {
        if (argCount != 1) {
            set_err(out, "BADARGS");
        } else {
            Layer *layer = store_find(store, args[0]);
            if (layer == NULL) {
                set_err(out, "NOENT");
            } else {
                hist_line(layer, out);
            }
        }
    } else if (strcmp(name, "RANK") == 0) {
        long long limit = 0;
        if (argCount != 1) {
            set_err(out, "BADARGS");
        } else if (!parse_uint(args[0], &limit) || limit < 1 || limit > 1000) {
            set_err(out, "RANGE");
        } else {
            rank_line(store, (int)limit, out);
        }
    } else {
        set_err(out, "SYNTAX");
    }
}

int run(void) {
    Store store;
    History history;
    char line[512];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    char out[OUT_SIZE];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char first[TOKEN_MAX];
        upper_copy(first, tokens[0]);
        if (strcmp(first, "QUIT") == 0) {
            break;
        }
        char *argv[MAX_TOKENS];
        for (int i = 0; i < count; ++i) {
            argv[i] = tokens[i];
        }
        dispatch(&store, &history, argv, count, out);
        printf("%s\n", out);
    }
    store_free(&store);
    history_free(&history);
    return 0;
}

int main(void) {
    return run();
}
