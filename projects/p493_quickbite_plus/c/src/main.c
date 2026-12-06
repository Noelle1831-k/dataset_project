#include "app.h"

static char output[MAX_LINES][MAX_LINE];

static int emit(const char *text) {
    snprintf(output[0], MAX_LINE, "%s", text);
    return 1;
}

static int emit_err(const char *err) {
    snprintf(output[0], MAX_LINE, "ERR %s", err);
    return 1;
}

static int dispatch(Store *store, History *history, char **tokens, int count) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ADD_RESTAURANT") == 0) {
        if (!arity(count, 6, 6)) {
            return emit("ERR ARGS");
        }
        MutResult out = add_restaurant(store, tokens);
        if (!out.ok) {
            return emit_err(out.err);
        }
        history_record(history, "RESTAURANT", tokens[1], NULL);
        return emit(out.line);
    }
    if (strcmp(cmd, "ADD_DISH") == 0) {
        if (!arity(count, 7, 7)) {
            return emit("ERR ARGS");
        }
        MutResult out = add_dish(store, tokens);
        if (!out.ok) {
            return emit_err(out.err);
        }
        history_record(history, "DISH", tokens[1], NULL);
        return emit(out.line);
    }
    if (strcmp(cmd, "ADD_USER") == 0) {
        if (!arity(count, 5, 5)) {
            return emit("ERR ARGS");
        }
        MutResult out = add_user(store, tokens);
        if (!out.ok) {
            return emit_err(out.err);
        }
        history_record(history, "USER", tokens[1], NULL);
        return emit(out.line);
    }
    if (strcmp(cmd, "ORDER") == 0) {
        if (!arity(count, 6, 6)) {
            return emit("ERR ARGS");
        }
        MutResult out = place_order(store, tokens);
        if (!out.ok) {
            return emit_err(out.err);
        }
        history_record(history, "ORDER", tokens[1], &out.payload);
        return emit(out.line);
    }
    if (strcmp(cmd, "CANCEL") == 0) {
        if (!arity(count, 2, 2)) {
            return emit("ERR ARGS");
        }
        MutResult out = cancel_order(store, tokens);
        if (!out.ok) {
            return emit_err(out.err);
        }
        history_record(history, "CANCEL", tokens[1], &out.payload);
        return emit(out.line);
    }
    if (strcmp(cmd, "MENU") == 0) {
        if (!arity(count, 2, 4)) {
            return emit("ERR ARGS");
        }
        if (!valid_token(tokens[1])) {
            return emit("ERR BAD_ID");
        }
        int max_price = 99999;
        int limit = 50;
        if (count >= 3) {
            const char *err = check_int(tokens[2], 0, 99999, &max_price);
            if (err != NULL) {
                return emit_err(err);
            }
        }
        if (count == 4) {
            const char *err = check_int(tokens[3], 1, 50, &limit);
            if (err != NULL) {
                return emit_err(err);
            }
        }
        if (store_restaurant(store, tokens[1]) == NULL) {
            return emit("ERR NO_RESTAURANT");
        }
        int written = menu_lines(store, tokens[1], max_price, limit, output);
        snprintf(output[written], MAX_LINE, "END %d", written);
        return written + 1;
    }
    if (strcmp(cmd, "RECOMMEND") == 0) {
        if (!arity(count, 3, 3)) {
            return emit("ERR ARGS");
        }
        if (!valid_token(tokens[1])) {
            return emit("ERR BAD_ID");
        }
        int k = 0;
        const char *err = check_int(tokens[2], 1, 20, &k);
        if (err != NULL) {
            return emit_err(err);
        }
        User *guest = store_user(store, tokens[1]);
        if (guest == NULL) {
            return emit("ERR NO_USER");
        }
        int written = recommend_lines(store, guest, k, output);
        snprintf(output[written], MAX_LINE, "END %d", written);
        return written + 1;
    }
    if (strcmp(cmd, "KIT") == 0) {
        if (!arity(count, 4, 4)) {
            return emit("ERR ARGS");
        }
        if (!valid_token(tokens[1])) {
            return emit("ERR BAD_ID");
        }
        int weeks = 0;
        const char *err = check_int(tokens[2], 1, 8, &weeks);
        if (err != NULL) {
            return emit_err(err);
        }
        int budget = 0;
        err = check_int(tokens[3], 0, 1000000, &budget);
        if (err != NULL) {
            return emit_err(err);
        }
        if (store_user(store, tokens[1]) == NULL) {
            return emit("ERR NO_USER");
        }
        return kit_lines(store, weeks, budget, output);
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (!arity(count, 1, 1)) {
            return emit("ERR ARGS");
        }
        return stats_lines(store, history, output);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (!arity(count, 1, 1)) {
            return emit("ERR ARGS");
        }
        char line[MAX_LINE];
        const char *err = history_undo(history, store, line, sizeof(line));
        if (err != NULL) {
            return emit_err(err);
        }
        return emit(line);
    }
    return emit("ERR UNKNOWN");
}

int main(void) {
    static Store store;
    static History history;
    char buffer[1024];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&history);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        int count = tokenize(buffer, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        int written = dispatch(&store, &history, tokens, count);
        for (int index = 0; index < written; index += 1) {
            printf("%s\n", output[index]);
        }
    }
    return 0;
}
