#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static int is_mutating(const char *command) {
    return strcmp(command, "ADD") == 0 || strcmp(command, "TRIM") == 0 ||
           strcmp(command, "MERGE") == 0 || strcmp(command, "EFFECT") == 0 ||
           strcmp(command, "AUDIO") == 0 || strcmp(command, "OVERLAY") == 0;
}

static int parse_time_token(const char *text, long long *value) {
    if (!parse_bounded(text, 0, MAX_TIME, value)) {
        return 0;
    }
    return 1;
}

static int parse_span(char **tokens, long long *low, long long *high) {
    if (!parse_time_token(tokens[1], low)) {
        return 0;
    }
    if (!parse_time_token(tokens[2], high)) {
        return 0;
    }
    return *low <= *high;
}

static const char *handle_mutation(char **tokens, int count, Store *store) {
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0 && count == 6) {
        long long start = 0;
        long long duration = 0;
        long long gain = 0;
        if (!parse_bounded(tokens[2], 0, MAX_TIME, &start) ||
            !parse_bounded(tokens[3], 1, MAX_TIME, &duration) ||
            !parse_bounded(tokens[5], -MAX_GAIN, MAX_GAIN, &gain)) {
            return "ARG";
        }
        if (!valid_id(tokens[1]) || !valid_kind(tokens[4])) {
            return "ARG";
        }
        return add_clip(store, tokens[1], start, duration, tokens[4][0], gain);
    }
    if (strcmp(command, "TRIM") == 0 && count == 3) {
        long long duration = 0;
        if (!valid_id(tokens[1]) ||
            !parse_bounded(tokens[2], 1, MAX_TIME, &duration)) {
            return "ARG";
        }
        return trim_clip(store, tokens[1], duration);
    }
    if (strcmp(command, "MERGE") == 0 && count == 4) {
        if (!valid_id(tokens[1]) || !valid_id(tokens[2]) || !valid_id(tokens[3])) {
            return "ARG";
        }
        return merge_clips(store, tokens[1], tokens[2], tokens[3]);
    }
    if (strcmp(command, "EFFECT") == 0 && count == 4) {
        long long intensity = 0;
        if (!valid_id(tokens[1]) || !valid_filter(tokens[2]) ||
            !parse_bounded(tokens[3], 0, MAX_INTENSITY, &intensity)) {
            return "ARG";
        }
        return effect_clip(store, tokens[1], tokens[2], intensity);
    }
    if (strcmp(command, "AUDIO") == 0 && count == 3) {
        long long gain = 0;
        if (!valid_id(tokens[1]) ||
            !parse_bounded(tokens[2], -MAX_GAIN, MAX_GAIN, &gain)) {
            return "ARG";
        }
        return audio_clip(store, tokens[1], gain);
    }
    if (strcmp(command, "OVERLAY") == 0 && count == 3) {
        long long overlays = 0;
        if (!valid_id(tokens[1]) ||
            !parse_bounded(tokens[2], 0, MAX_OVERLAYS, &overlays)) {
            return "ARG";
        }
        return overlay_clip(store, tokens[1], overlays);
    }
    return "SYNTAX";
}

static void dispatch(char **tokens, int count, Store *store, History *history) {
    const char *command = tokens[0];
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            fail("SYNTAX");
            return;
        }
        char action[16];
        if (!history_undo(history, store, action)) {
            fail("NOTHING");
        } else {
            printf("OK UNDO %s\n", action);
        }
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        long long low = 0;
        long long high = 0;
        if (count != 3 || !parse_span(tokens, &low, &high)) {
            fail(count == 3 ? "ARG" : "SYNTAX");
        } else {
            render_query(store, low, high);
        }
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        long long limit = 0;
        if (count != 2) {
            fail("SYNTAX");
        } else if (!parse_bounded(tokens[1], 1, 1000000, &limit)) {
            fail("ARG");
        } else {
            render_rank(store, limit);
        }
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            fail("SYNTAX");
        } else {
            render_stats(store);
        }
        return;
    }
    if (strcmp(command, "EXPORT") == 0) {
        long long low = 0;
        long long high = 0;
        if (count != 3 || !parse_span(tokens, &low, &high)) {
            fail(count == 3 ? "ARG" : "SYNTAX");
        } else {
            render_export(store, low, high);
        }
        return;
    }
    if (!is_mutating(command)) {
        fail("SYNTAX");
        return;
    }
    history_record(history, store, command);
    const char *result = handle_mutation(tokens, count, store);
    if (result != NULL) {
        history_discard(history);
        fail(result);
        return;
    }
    if (strcmp(command, "MERGE") == 0) {
        printf("OK MERGE %s\n", tokens[3]);
    } else {
        printf("OK %s %s\n", command, tokens[1]);
    }
}

int main(void) {
    Store *store = (Store *)malloc(sizeof(Store));
    History *history = (History *)malloc(sizeof(History));
    if (store == NULL || history == NULL) {
        free(store);
        free(history);
        return 0;
    }
    store->count = 0;
    history_init(history);
    char line[4096];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(tokens, count, store, history);
    }
    free(history);
    free(store);
    return 0;
}
