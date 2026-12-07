#include "app.h"

static void dispatch(Store *store, Args *args, Output *out) {
    char command[TOKEN_MAX];
    Args rest;
    strcpy(command, args->tok[0]);
    str_upper(command);
    rest.count = args->count - 1;
    int i = 1;
    while (i < args->count) {
        strcpy(rest.tok[i - 1], args->tok[i]);
        i += 1;
    }
    if (strcmp(command, "ADD") == 0) {
        add_item(store, &rest, out);
        return;
    }
    if (strcmp(command, "SET") == 0) {
        set_item(store, &rest, out);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        del_item(store, &rest, out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (rest.count != 0) {
            out_push(out, "ERR SYNTAX");
            return;
        }
        undo(store, out);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        long long low = 0;
        long long high = 0;
        long long min_sat = 0;
        if (rest.count < 2 || rest.count > 3) {
            out_push(out, "ERR SYNTAX");
            return;
        }
        int ok_low = parse_int_strict(rest.tok[0], &low);
        int ok_high = parse_int_strict(rest.tok[1], &high);
        if (rest.count == 3 && !parse_int_strict(rest.tok[2], &min_sat)) {
            out_push(out, "ERR ARG");
            return;
        }
        int out_low = 0;
        int out_high = 0;
        int out_sat = 0;
        if (!ok_low || !ok_high) {
            out_push(out, "ERR ARG");
            return;
        }
        if (!validate_range(low, high, min_sat, &out_low, &out_high, &out_sat)) {
            out_push(out, "ERR RANGE");
            return;
        }
        run_query(store, out_low, out_high, out_sat, out);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        long long probe = 0;
        int limit = 0;
        if (rest.count != 1) {
            out_push(out, "ERR SYNTAX");
            return;
        }
        if (!parse_int_strict(rest.tok[0], &probe)) {
            out_push(out, "ERR ARG");
            return;
        }
        if (!validate_limit(rest.tok[0], &limit)) {
            out_push(out, "ERR RANGE");
            return;
        }
        rank_items(store, limit, out);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (rest.count != 0) {
            out_push(out, "ERR SYNTAX");
            return;
        }
        collect_stats(store, out);
        return;
    }
    out_push(out, "ERR UNKNOWN");
}

int main(void) {
    static char buffer[8192];
    Store store;
    store_init(&store);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        Args args;
        args.count = 0;
        if (split_line(buffer, &args) == 0) {
            continue;
        }
        char head[TOKEN_MAX];
        strcpy(head, args.tok[0]);
        str_upper(head);
        if (strcmp(head, "QUIT") == 0) {
            break;
        }
        Output out;
        out_init(&out);
        dispatch(&store, &args, &out);
        for (int i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
    return 0;
}
