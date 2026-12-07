#include "app.h"

static void set_error(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

int dispatch(Store *store, History *history, char *tokens[], int count, char *out, size_t cap) {
    char head[20];
    if (count == 0 || !command_of(tokens[0], head, sizeof(head))) {
        set_error(out, cap, "E_CMD");
        return 0;
    }
    char **args = tokens + 1;
    int nargs = count - 1;
    if (strcmp(head, "LOAD") == 0 || strcmp(head, "SAMPLE") == 0 ||
        strcmp(head, "SET") == 0 || strcmp(head, "DEL") == 0) {
        Outcome result;
        if (strcmp(head, "LOAD") == 0) {
            result = do_load(store, args, nargs);
        } else if (strcmp(head, "SAMPLE") == 0) {
            result = do_sample(store, args, nargs);
        } else if (strcmp(head, "SET") == 0) {
            result = do_set(store, args, nargs);
        } else {
            result = do_del(store, args, nargs);
        }
        if (!result.ok) {
            set_error(out, cap, result.code);
            return 0;
        }
        history_push(history, &result.inverse);
        snprintf(out, cap, "%s", result.text);
        return 0;
    }
    if (strcmp(head, "QUERY") == 0) {
        if (nargs != 3) {
            set_error(out, cap, "E_ARG");
            return 0;
        }
        if (!valid_track_id(args[0])) {
            set_error(out, cap, "E_ARG");
            return 0;
        }
        Track *track = store_find(store, args[0]);
        if (track == NULL) {
            set_error(out, cap, "E_NOENT");
            return 0;
        }
        long long low = 0;
        long long high = 0;
        if (!parse_ms(args[1], &low) || !parse_ms(args[2], &high)) {
            set_error(out, cap, "E_ARG");
            return 0;
        }
        if (low > high) {
            set_error(out, cap, "E_RANGE");
            return 0;
        }
        if (!format_range(track, low, high, out, cap)) {
            set_error(out, cap, "E_ARG");
        }
        return 0;
    }
    if (strcmp(head, "STATS") == 0) {
        if (nargs != 1) {
            set_error(out, cap, "E_ARG");
            return 0;
        }
        if (!valid_track_id(args[0])) {
            set_error(out, cap, "E_ARG");
            return 0;
        }
        Track *track = store_find(store, args[0]);
        if (track == NULL) {
            set_error(out, cap, "E_NOENT");
            return 0;
        }
        format_stats(track, out, cap);
        return 0;
    }
    if (strcmp(head, "RANK") == 0) {
        if (nargs != 1) {
            set_error(out, cap, "E_ARG");
            return 0;
        }
        int k = 0;
        if (!parse_k(args[0], &k)) {
            set_error(out, cap, "E_K");
            return 0;
        }
        if (!format_rank(store, k, out, cap)) {
            set_error(out, cap, "E_ARG");
        }
        return 0;
    }
    if (strcmp(head, "UNDO") == 0) {
        if (nargs != 0) {
            set_error(out, cap, "E_ARG");
            return 0;
        }
        if (history_empty(history)) {
            set_error(out, cap, "E_UNDO");
            return 0;
        }
        Record record;
        if (!history_pop(history, &record)) {
            set_error(out, cap, "E_UNDO");
            return 0;
        }
        char label[20];
        history_label(&record, label, sizeof(label));
        if (!history_apply(store, &record)) {
            set_error(out, cap, "E_UNDO");
            return 0;
        }
        snprintf(out, cap, "OK UNDO %s", label);
        return 0;
    }
    set_error(out, cap, "E_CMD");
    return 0;
}

int main(void) {
    Store store;
    History history;
    memset(&store, 0, sizeof(store));
    history_init(&history);
    char line[1024];
    char out[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = tokenize(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        char head[20];
        if (!command_of(tokens[0], head, sizeof(head))) {
            printf("ERR E_CMD\n");
            continue;
        }
        if (strcmp(head, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count, out, sizeof(out));
        printf("%s\n", out);
    }
    store_free(&store);
    history_free(&history);
    return 0;
}
