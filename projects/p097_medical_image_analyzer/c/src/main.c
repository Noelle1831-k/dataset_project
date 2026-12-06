#include "app.h"

static char line_buffer[1024];

int dispatch(Store *store, char toks[][TOKEN_MAX], int ntoks) {
    char (*args)[TOKEN_MAX] = toks + 1;
    int nargs = ntoks - 1;
    if (strcmp(toks[0], "STUDY") == 0) {
        return cmd_study(store, args, nargs);
    }
    if (strcmp(toks[0], "LESION") == 0) {
        return cmd_lesion(store, args, nargs);
    }
    if (strcmp(toks[0], "MEASURE") == 0) {
        return cmd_measure(store, args, nargs);
    }
    if (strcmp(toks[0], "UPDATE") == 0) {
        return cmd_update(store, args, nargs);
    }
    if (strcmp(toks[0], "DELETE") == 0) {
        return cmd_delete(store, args, nargs);
    }
    if (strcmp(toks[0], "UNDO") == 0) {
        return cmd_undo(store, args, nargs);
    }
    if (strcmp(toks[0], "QUERY") == 0) {
        return cmd_query(store, args, nargs);
    }
    if (strcmp(toks[0], "RANK") == 0) {
        return cmd_rank(store, args, nargs);
    }
    if (strcmp(toks[0], "STATS") == 0) {
        return cmd_stats(store, args, nargs);
    }
    if (strcmp(toks[0], "REPORT") == 0) {
        return cmd_report(store, args, nargs);
    }
    if (strcmp(toks[0], "RESET") == 0) {
        if (nargs != 0) {
            printf("ERR ARG\n");
            return 1;
        }
        store_reset(store);
        printf("RESET\n");
        return 0;
    }
    printf("ERR SYNTAX\n");
    return 1;
}

static int read_line(void) {
    int len = 0;
    int ch = 0;
    while (ch != '\n' && ch != EOF) {
        ch = fgetc(stdin);
        if (ch == EOF) {
            break;
        }
        if (ch == '\n') {
            break;
        }
        if (len < (int)sizeof(line_buffer) - 1) {
            line_buffer[len] = (char)ch;
            len += 1;
        }
    }
    line_buffer[len] = '\0';
    if (ch == EOF && len == 0) {
        return 0;
    }
    return 1;
}

void run_batch(Store *store, int k) {
    char toks[MAX_TOKENS][TOKEN_MAX];
    int mark_value = undo_depth(store);
    int failed = 0;
    int applied = 0;
    while (applied < k) {
        int ntoks = 0;
        if (!read_line()) {
            printf("ERR ARG\n");
            failed = 1;
            break;
        }
        ntoks = tokenize(line_buffer, toks, MAX_TOKENS);
        if (ntoks == 0) {
            continue;
        }
        applied += 1;
        if (dispatch(store, toks, ntoks)) {
            failed = 1;
        }
    }
    if (failed) {
        rollback_to(store, mark_value);
        printf("BATCH ROLLBACK\n");
    }
}

int run_loop(void) {
    static Store store;
    char toks[MAX_TOKENS][TOKEN_MAX];
    store_reset(&store);
    while (read_line()) {
        int ntoks = tokenize(line_buffer, toks, MAX_TOKENS);
        if (ntoks == 0) {
            continue;
        }
        if (strcmp(toks[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(toks[0], "BATCH") == 0) {
            int k = 0;
            if (ntoks != 2) {
                printf("ERR ARG\n");
                continue;
            }
            if (!parse_int(toks[1], &k) || k < 1 || k > MAX_BATCH) {
                printf("ERR OVERFLOW\n");
                continue;
            }
            run_batch(&store, k);
            continue;
        }
        dispatch(&store, toks, ntoks);
    }
    return 0;
}

int main(void) {
    return run_loop();
}
