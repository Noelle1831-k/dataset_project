#include "app.h"

static void dispatch(Store *st, History *hist, char **tokens, int count, char *out) {
    const char *verb = tokens[0];
    char **args = &tokens[1];
    int argc = count - 1;
    if (strcmp(verb, "ADD") == 0) {
        cmd_add(st, hist, args, argc, out);
        return;
    }
    if (strcmp(verb, "IMPORT") == 0) {
        cmd_import(st, hist, args, argc, out);
        return;
    }
    if (strcmp(verb, "SET") == 0) {
        cmd_set(st, hist, args, argc, out);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        cmd_del(st, hist, args, argc, out);
        return;
    }
    if (strcmp(verb, "MOVE") == 0) {
        cmd_move(st, hist, args, argc, out);
        return;
    }
    if (strcmp(verb, "QUERY") == 0) {
        cmd_query(st, args, argc, out);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        cmd_rank(st, args, argc, out);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (argc != 0) {
            set_err(out, "ARGS");
            return;
        }
        cmd_stats(st, out);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (argc != 0) {
            set_err(out, "ARGS");
            return;
        }
        hist_undo(hist, st, out);
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        int start = 0;
        int count2 = 0;
        const char *code = parse_slice_args(args, argc, &start, &count2);
        if (code != NULL) {
            set_err(out, code);
            return;
        }
        cmd_list(st, start, count2, out);
        return;
    }
    set_err(out, "UNKNOWN");
}

int main(void) {
    static char line[32768];
    static char *tokens[6002];
    static char out[OUT_SIZE];
    Store st;
    History hist;
    store_init(&st);
    if (!hist_init(&hist, MAX_FRAMES)) {
        return 1;
    }
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, 6002);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&st, &hist, tokens, count, out);
        printf("%s\n", out);
    }
    hist_clear(&hist);
    free(hist.frames);
    hist.frames = NULL;
    return 0;
}
