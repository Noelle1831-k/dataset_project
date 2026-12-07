#include "app.h"

static int command_is(const char *text, const char *name) {
    size_t len = strlen(text);
    if (len != strlen(name)) {
        return 0;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        if (ch != name[i]) {
            return 0;
        }
    }
    return 1;
}

int dispatch(Store *store, History *history, char **tokens, int count) {
    char *command = tokens[0];
    char **args = tokens + 1;
    int argc = count - 1;
    if (command_is(command, "DEF")) {
        return cmd_def(store, history, args, argc);
    }
    if (command_is(command, "BG")) {
        return cmd_bg(store, history, args, argc);
    }
    if (command_is(command, "SELECT")) {
        return cmd_select(store, history, args, argc);
    }
    if (command_is(command, "REPLACE")) {
        return cmd_replace(store, history, args, argc);
    }
    if (command_is(command, "CROP")) {
        return cmd_crop(store, history, args, argc);
    }
    if (command_is(command, "QUERY")) {
        return cmd_query(store, history, args, argc);
    }
    if (command_is(command, "TOP")) {
        return cmd_top(store, history, args, argc);
    }
    if (command_is(command, "STATS")) {
        return cmd_stats(store, history, args, argc);
    }
    if (command_is(command, "UNDO")) {
        if (argc != 0) {
            return fail("ARGS", "");
        }
        char op[8];
        if (!history_undo(history, store, op)) {
            return 0;
        }
        printf("OK UNDO %s\n", op);
        return 1;
    }
    return fail("UNKNOWN", "");
}

int run(FILE *input, Store *store, History *history) {
    char line[4096];
    while (fgets(line, sizeof(line), input) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        if (command_is(tokens[0], "QUIT")) {
            break;
        }
        char *argv[MAX_TOKENS];
        for (int i = 0; i < count; ++i) {
            argv[i] = tokens[i];
        }
        if (!dispatch(store, history, argv, count)) {
            printf("%s\n", err_render());
        }
    }
    return 0;
}

int main(void) {
    static Store store;
    static History history;
    return run(stdin, &store, &history);
}
