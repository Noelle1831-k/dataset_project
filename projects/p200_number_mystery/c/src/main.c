#include "app.h"

void print_err(const char *code) {
    printf("ERR %s\n", code);
}

static void upper_of(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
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

int dispatch(Store *st, char **toks, int ntok) {
    char cmd[24];
    upper_of(toks[0], cmd, sizeof(cmd));
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(cmd, "LEVEL") == 0) {
        cmd_create(st, toks, ntok);
    } else if (strcmp(cmd, "SHOW") == 0) {
        cmd_show(st, toks, ntok);
    } else if (strcmp(cmd, "ANSWER") == 0) {
        cmd_answer(st, toks, ntok);
    } else if (strcmp(cmd, "HINT") == 0) {
        cmd_hint(st, toks, ntok);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(st, toks, ntok);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(st, toks, ntok);
    } else if (strcmp(cmd, "TOP") == 0) {
        cmd_top(st, toks, ntok);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(st, toks, ntok);
    } else {
        print_err("UNKNOWN_CMD");
    }
    return 0;
}

int run_stream(void) {
    Store store;
    char line[1024];
    char *toks[MAX_TOKENS];
    store_init(&store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntok = tokenize(line, toks, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (dispatch(&store, toks, ntok)) {
            return 0;
        }
    }
    return 0;
}

int main(void) {
    return run_stream();
}
