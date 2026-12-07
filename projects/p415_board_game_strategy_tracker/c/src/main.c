#include "app.h"

void dispatch(Store *st, History *hist, char fields[][FIELD_MAX], int n) {
    char cmd[FIELD_MAX];
    upper_token(fields[0], cmd, sizeof(cmd));
    if (strcmp(cmd, "INIT") == 0) {
        do_init(st, fields, n);
        return;
    }
    if (!st->active) {
        print_err("NO_SESSION");
        return;
    }
    if (strcmp(cmd, "ADD") == 0) {
        do_add(st, hist, fields, n);
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        do_upd(st, hist, fields, n);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        do_del(st, hist, fields, n);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        do_undo(st, hist, fields, n);
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        do_query(st, fields, n);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        do_top(st, fields, n);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (n != 1) {
            print_err("SYNTAX");
            return;
        }
        do_stats(st);
        return;
    }
    print_err("SYNTAX");
}

int main(void) {
    static Store store;
    static History hist;
    static char fields[MAX_FIELDS][FIELD_MAX];
    char line[4096];
    char cmd[FIELD_MAX];
    store_reset(&store);
    hist_reset(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int n = split_fields(line, fields, MAX_FIELDS);
        if (n == 0) {
            continue;
        }
        upper_token(fields[0], cmd, sizeof(cmd));
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, fields, n);
    }
    hist_free(&hist);
    return 0;
}
