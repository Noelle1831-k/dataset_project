#include "app.h"

static bool dispatch_line(LedgerStore *eng, char *line) {
    char *tokens[8];
    int ntok = tokenize_line(line, tokens, 8);
    if (ntok == 0) {
        return false;
    }
    const char *cmd = tokens[0];
    if (strcmp(cmd, "QUIT") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        return true;
    }
    if (strcmp(cmd, "BUDGET") == 0) {
        int64_t cents = 0;
        if (ntok != 3 || !parse_pos_int64(tokens[2], &cents)) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_set_budget(eng, tokens[1], cents);
        return false;
    }
    if (strcmp(cmd, "ADD") == 0) {
        int64_t cents = 0;
        if (ntok != 4 || !parse_pos_int64(tokens[2], &cents)) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_add_expense(eng, tokens[1], cents, tokens[3]);
        return false;
    }
    if (strcmp(cmd, "DEL") == 0) {
        int64_t eid = 0;
        if (ntok != 2 || !parse_pos_int64(tokens[1], &eid)) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_delete_expense(eng, eid);
        return false;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        history_revert_last(eng);
        return false;
    }
    if (strcmp(cmd, "RANGE") == 0) {
        int64_t lo = 0;
        int64_t hi = 0;
        if (ntok != 3 || !parse_range_bounds(tokens[1], tokens[2], &lo, &hi)) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_query_range(eng, lo, hi);
        return false;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_stats(eng);
        return false;
    }
    if (strcmp(cmd, "SUMMARY") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_summary(eng);
        return false;
    }
    if (strcmp(cmd, "TOP") == 0) {
        int64_t k = 0;
        if (ntok != 2 || !parse_pos_int64(tokens[1], &k)) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_top_categories(eng, k);
        return false;
    }
    if (strcmp(cmd, "LIST") == 0) {
        if (ntok != 2) {
            puts("ERR BAD_ARG");
            return false;
        }
        cmd_list_category(eng, tokens[1]);
        return false;
    }
    puts("ERR INVALID_CMD");
    return false;
}

int main(void) {
    LedgerStore eng;
    store_init(&eng);
    char buf[4096];
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        if (dispatch_line(&eng, buf)) {
            break;
        }
    }
    store_free(&eng);
    return 0;
}
