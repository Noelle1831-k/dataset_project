#include "app.h"

void out_push(Out *out, const char *text) {
    if (out->count >= OUT_MAX) {
        return;
    }
    strncpy(out->lines[out->count], text, (size_t)(OUT_LINE - 1));
    out->lines[out->count][OUT_LINE - 1] = '\0';
    out->count += 1;
}

void out_pushf(Out *out, const char *fmt, ...) {
    va_list ap;
    if (out->count >= OUT_MAX) {
        return;
    }
    va_start(ap, fmt);
    vsnprintf(out->lines[out->count], (size_t)OUT_LINE, fmt, ap);
    va_end(ap);
    out->count += 1;
}

void dispatch_command(Store *store, History *hist, char **toks, int ntok, Out *out) {
    char **args = &toks[1];
    int argc = ntok - 1;
    const char *cmd = toks[0];
    out->count = 0;
    if (strcmp(cmd, "DEF") == 0) {
        handle_def(store, hist, args, argc, out);
        return;
    }
    if (strcmp(cmd, "STOP") == 0) {
        handle_stop(store, hist, args, argc, out);
        return;
    }
    if (strcmp(cmd, "SET") == 0) {
        handle_set(store, hist, args, argc, out);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        handle_del(store, hist, args, argc, out);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(store, hist, args, argc, out);
        return;
    }
    if (strcmp(cmd, "SAMPLE") == 0) {
        handle_sample(store, args, argc, out);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        handle_top(store, args, argc, out);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (argc != 0) {
            out_push(out, "ERR ARG");
            return;
        }
        stats_lines(store, out);
        return;
    }
    out_push(out, "ERR CMD");
}

int main(void) {
    char line[1024];
    char *toks[MAX_TOKENS];
    Store store;
    History hist;
    Out out;
    store.count = 0;
    hist.start = 0;
    hist.count = 0;
    hist.slots = (Snapshot *)calloc((size_t)HISTORY_LIMIT, sizeof(Snapshot));
    if (hist.slots == NULL) {
        return 1;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntok = split_tokens(line, toks, MAX_TOKENS);
        int i;
        if (ntok == 0) {
            continue;
        }
        if (strcmp(toks[0], "QUIT") == 0) {
            break;
        }
        dispatch_command(&store, &hist, toks, ntok, &out);
        for (i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    free(hist.slots);
    return 0;
}
