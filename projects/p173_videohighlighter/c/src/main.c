#include "app.h"

void dispatch(Store *store, History *hist, char **tokens, int ntok, Out *out) {
    if (word_equals(tokens[0], "CONFIG")) {
        cmd_config(store, hist, tokens, ntok, out);
        return;
    }
    if (word_equals(tokens[0], "ADD")) {
        cmd_add(store, hist, tokens, ntok, out);
        return;
    }
    if (word_equals(tokens[0], "UPDATE")) {
        cmd_update(store, hist, tokens, ntok, out);
        return;
    }
    if (word_equals(tokens[0], "DEL")) {
        cmd_del(store, hist, tokens, ntok, out);
        return;
    }
    if (word_equals(tokens[0], "UNDO")) {
        cmd_undo(store, hist, tokens, ntok, out);
        return;
    }
    if (word_equals(tokens[0], "BUILD")) {
        cmd_build(store, tokens, ntok, out);
        return;
    }
    if (word_equals(tokens[0], "LIST")) {
        cmd_list(store, tokens, ntok, out);
        return;
    }
    if (word_equals(tokens[0], "STATS")) {
        cmd_stats(store, tokens, ntok, out);
        return;
    }
    out_add(out, "ERR CMD");
}

int main(void) {
    static Store store;
    static History hist;
    static Out out;
    static char line[LINE_MAX_LEN];
    static char work[LINE_MAX_LEN];
    static char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&hist);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int ntok = tokenize_line(line, work, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (word_equals(tokens[0], "QUIT")) {
            break;
        }
        out_reset(&out);
        dispatch(&store, &hist, tokens, ntok, &out);
        int i = 0;
        while (i < out.count) {
            fputs(out.text[i], stdout);
            fputc('\n', stdout);
            i += 1;
        }
    }
    history_free(&hist);
    return 0;
}
