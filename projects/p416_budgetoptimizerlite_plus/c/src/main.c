#include "app.h"

static void dispatch(Store *s, char *toks[], int ntok, Out *out) {
    const char *err = NULL;
    if (strcmp(toks[0], "ADD") == 0) {
        err = do_add(s, toks, ntok);
        if (err != NULL) {
            out_add(out, "ERR %s", err);
        } else {
            out_add(out, "OK ADD %s", toks[1]);
        }
    } else if (strcmp(toks[0], "UPDATE") == 0) {
        err = do_update(s, toks, ntok);
        if (err != NULL) {
            out_add(out, "ERR %s", err);
        } else {
            out_add(out, "OK UPDATE %s", toks[1]);
        }
    } else if (strcmp(toks[0], "DEL") == 0) {
        err = do_del(s, toks, ntok);
        if (err != NULL) {
            out_add(out, "ERR %s", err);
        } else {
            out_add(out, "OK DEL %s", toks[1]);
        }
    } else if (strcmp(toks[0], "LIMIT") == 0) {
        err = do_limit(s, toks, ntok);
        if (err != NULL) {
            out_add(out, "ERR %s", err);
        } else {
            out_add(out, "OK LIMIT %s", toks[1]);
        }
    } else if (strcmp(toks[0], "UNDO") == 0) {
        long long steps = 0;
        if (ntok != 2 || !parse_ll(toks[1], &steps) || steps < 1 || steps > 100000) {
            out_add(out, "ERR E_ARG");
        } else {
            out_add(out, "OK UNDO %d", hist_undo(s, (int)steps));
        }
    } else if (strcmp(toks[0], "LIST") == 0) {
        err = run_list(s, toks, ntok, out);
        if (err != NULL) {
            out_add(out, "ERR %s", err);
        }
    } else if (strcmp(toks[0], "RANK") == 0) {
        err = run_rank(s, toks, ntok, out);
        if (err != NULL) {
            out_add(out, "ERR %s", err);
        }
    } else if (strcmp(toks[0], "REPORT") == 0) {
        if (ntok != 1) {
            out_add(out, "ERR E_ARG");
        } else {
            report_lines(s, out);
        }
    } else {
        out_add(out, "ERR E_CMD");
    }
}

int main(void) {
    Store store;
    store_init(&store);
    char buffer[512];
    while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
        char *toks[TOK_MAX];
        int ntok = split_ws(buffer, toks, TOK_MAX);
        if (ntok == 0) {
            continue;
        }
        upper_str(toks[0]);
        if (strcmp(toks[0], "QUIT") == 0) {
            break;
        }
        Out out;
        out_init(&out);
        dispatch(&store, toks, ntok, &out);
        for (int i = 0; i < out.count; i += 1) {
            fputs(out.lines[i], stdout);
            fputc('\n', stdout);
        }
        out_free(&out);
    }
    return 0;
}
