#include "app.h"

void out_reset(Out *out) {
    out->count = 0;
}

void out_add(Out *out, const char *text) {
    if (out->count >= OUT_MAX) {
        return;
    }
    snprintf(out->lines[out->count], OUT_LINE_LEN, "%s", text);
    out->count += 1;
}

static void out_flush(Out *out) {
    int index = 0;
    while (index < out->count) {
        printf("%s\n", out->lines[index]);
        index += 1;
    }
}

static int is_exit_command(const char *command) {
    if (strcmp(command, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(command, "EOF") == 0) {
        return 1;
    }
    return 0;
}

void dispatch(Store *store, char **toks, int ntok, Out *out) {
    const char *command = toks[0];
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, toks, ntok, out);
    } else if (strcmp(command, "PREF") == 0) {
        cmd_pref(store, toks, ntok, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        cmd_update(store, toks, ntok, out);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(store, toks, ntok, out);
    } else if (strcmp(command, "UNDO") == 0) {
        if (ntok != 1) {
            out_add(out, "ERR BAD_ARGS");
        } else {
            cmd_undo(store, toks, ntok, out);
        }
    } else if (strcmp(command, "REC") == 0) {
        cmd_rec(store, toks, ntok, out);
    } else if (strcmp(command, "SEARCH") == 0) {
        cmd_search(store, toks, ntok, out);
    } else if (strcmp(command, "STATS") == 0) {
        if (ntok != 1) {
            out_add(out, "ERR BAD_ARGS");
        } else {
            cmd_stats(store, toks, ntok, out);
        }
    } else {
        out_add(out, "ERR BAD_CMD");
    }
}

int main(void) {
    Store store;
    Out out;
    char raw[LINE_LEN];
    char buffer[LINE_LEN];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    out_reset(&out);
    while (fgets(raw, sizeof raw, stdin) != NULL) {
        int ntok = tokenize_line(raw, buffer, sizeof buffer, tokens, MAX_TOKENS);
        if (ntok < 0) {
            out_add(&out, "ERR BAD_ARGS");
            continue;
        }
        if (ntok == 0) {
            continue;
        }
        if (is_exit_command(tokens[0])) {
            break;
        }
        dispatch(&store, tokens, ntok, &out);
    }
    out_flush(&out);
    return 0;
}
