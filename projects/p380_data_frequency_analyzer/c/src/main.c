#include "app.h"

static void err(const char *code) {
    printf("ERR %s\n", code);
}

static void cmd_new(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs != 2) {
        err("SYNTAX");
        return;
    }
    long long cap = 0;
    if (!valid_name(args[0]) || !parse_cap(args[1], &cap)) {
        err("ARG");
        return;
    }
    do_new(app, args[0], (int)cap);
}

static void cmd_add(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs != 2) {
        err("SYNTAX");
        return;
    }
    long long value = 0;
    if (!parse_value(args[1], &value)) {
        err("ARG");
        return;
    }
    do_add(app, args[0], value);
}

static void cmd_del(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs != 2) {
        err("SYNTAX");
        return;
    }
    long long value = 0;
    if (!parse_value(args[1], &value)) {
        err("ARG");
        return;
    }
    do_del(app, args[0], value);
}

static void cmd_set(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs != 3) {
        err("SYNTAX");
        return;
    }
    long long slot = 0;
    long long value = 0;
    if (!parse_int_token(args[1], &slot) || !parse_value(args[2], &value)) {
        err("ARG");
        return;
    }
    do_set(app, args[0], (int)slot, value);
}

static void cmd_freq(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs != 1 && nargs != 3) {
        err("SYNTAX");
        return;
    }
    int index = find_ds(app, args[0]);
    if (index < 0) {
        err("NOENT");
        return;
    }
    bool has_range = nargs == 3;
    long long low = 0;
    long long high = 0;
    if (has_range) {
        if (!parse_int_token(args[1], &low) || !parse_int_token(args[2], &high)) {
            err("ARG");
            return;
        }
        if (low > high) {
            err("RANGE");
            return;
        }
    }
    FreqRow *rows = NULL;
    int n = 0;
    long long matched = 0;
    freq_table(&app->sets[index], has_range, low, has_range, high, &rows, &n, &matched);
    printf("FREQ %s %d %lld\n", args[0], n, matched);
    int i = 0;
    while (i < n) {
        printf("v %lld c %d\n", rows[i].value, rows[i].count);
        i += 1;
    }
    free(rows);
}

static void cmd_top(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs != 2) {
        err("SYNTAX");
        return;
    }
    long long count = 0;
    if (!parse_positive(args[1], &count)) {
        err("ARG");
        return;
    }
    int index = find_ds(app, args[0]);
    if (index < 0) {
        err("NOENT");
        return;
    }
    print_top(&app->sets[index], args[0], (int)count);
}

static void cmd_stats(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs != 1) {
        err("SYNTAX");
        return;
    }
    int index = find_ds(app, args[0]);
    if (index < 0) {
        err("NOENT");
        return;
    }
    if (app->sets[index].len == 0) {
        err("EMPTY");
        return;
    }
    print_stats(&app->sets[index], args[0]);
}

static void cmd_undo(App *app, char args[][TOKEN_SIZE], int nargs) {
    if (nargs > 1) {
        err("SYNTAX");
        return;
    }
    long long count = 1;
    if (nargs == 1 && !parse_positive(args[0], &count)) {
        err("ARG");
        return;
    }
    int applied = undo_many(app, (int)count);
    if (applied < 0) {
        err("UNDO");
        return;
    }
    printf("OK UNDO %d %d\n", applied, app->nhist);
}

static bool run_line(App *app, const char *line) {
    char buffer[1024];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    snprintf(buffer, sizeof(buffer), "%s", line);
    int count = split_ws(buffer, tokens, MAX_TOKENS);
    if (count == 0) {
        return true;
    }
    char (*args)[TOKEN_SIZE] = tokens + 1;
    int nargs = count - 1;
    const char *cmd = tokens[0];
    if (strcmp(cmd, "QUIT") == 0) {
        if (nargs != 0) {
            err("SYNTAX");
            return true;
        }
        return false;
    }
    if (strcmp(cmd, "NEW") == 0) {
        cmd_new(app, args, nargs);
    } else if (strcmp(cmd, "ADD") == 0) {
        cmd_add(app, args, nargs);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(app, args, nargs);
    } else if (strcmp(cmd, "SET") == 0) {
        cmd_set(app, args, nargs);
    } else if (strcmp(cmd, "FREQ") == 0) {
        cmd_freq(app, args, nargs);
    } else if (strcmp(cmd, "TOP") == 0) {
        cmd_top(app, args, nargs);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(app, args, nargs);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(app, args, nargs);
    } else {
        err("CMD");
    }
    return true;
}

int main(void) {
    App app;
    memset(&app, 0, sizeof(App));
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!run_line(&app, line)) {
            break;
        }
    }
    int i = 0;
    while (i < app.nsets) {
        free(app.sets[i].values);
        i += 1;
    }
    free(app.hist);
    return 0;
}
