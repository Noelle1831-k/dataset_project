#include "app.h"

/* Stdin -> stdout command router for the travel tracker engine. */

static void print_err(const char *code) {
    printf("ERR %s\n", code);
}

static void dispatch(Store *store, char tokens[][MAX_TOKEN], int count) {
    const char *verb = tokens[0];
    int nargs = count - 1;
    char (*args)[MAX_TOKEN] = tokens + 1;
    const char *err = NULL;
    if (strcmp(verb, "ADD") == 0) {
        if (nargs != 7 && nargs != 8) {
            print_err("SYNTAX");
            return;
        }
        err = mut_add(store, args, nargs);
        if (err != NULL) {
            print_err(err);
            return;
        }
        printf("OK ADD %s\nCOUNT %d\n", args[0], store->count);
        return;
    }
    if (strcmp(verb, "UPD") == 0) {
        if (nargs != 3) {
            print_err("SYNTAX");
            return;
        }
        err = mut_upd(store, args, nargs);
        if (err != NULL) {
            print_err(err);
            return;
        }
        printf("OK UPD %s\nCOUNT %d\n", args[0], store->count);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        if (nargs != 1) {
            print_err("SYNTAX");
            return;
        }
        err = mut_del(store, args, nargs);
        if (err != NULL) {
            print_err(err);
            return;
        }
        printf("OK DEL %s\nCOUNT %d\n", args[0], store->count);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (nargs > 1) {
            print_err("SYNTAX");
            return;
        }
        long long steps = 1;
        if (nargs == 1 && !parse_int(args[0], &steps)) {
            print_err("UNDO");
            return;
        }
        if (steps < 1 || steps > MAX_TRIPS) {
            print_err("UNDO");
            return;
        }
        err = hist_undo(store, (int)steps);
        if (err != NULL) {
            print_err(err);
            return;
        }
        printf("OK UNDO %lld\nCOUNT %d\n", steps, store->count);
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        if (nargs != 1) {
            print_err("SYNTAX");
            return;
        }
        const char *mode = normalize_mode(args[0]);
        if (mode == NULL) {
            print_err("MODE");
            return;
        }
        render_list(store, mode);
        return;
    }
    if (strcmp(verb, "TOP") == 0) {
        if (nargs != 1) {
            print_err("SYNTAX");
            return;
        }
        long long k = 0;
        if (!parse_int(args[0], &k) || k < 1 || k > MAX_TRIPS) {
            print_err("K");
            return;
        }
        render_top(store, (int)k);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (nargs != 0) {
            print_err("SYNTAX");
            return;
        }
        render_stats(store);
        return;
    }
    print_err("SYNTAX");
}

int main(void) {
    static Store store;
    char line[MAX_LINE];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    store_init(&store);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, tokens, count);
    }
    return 0;
}
