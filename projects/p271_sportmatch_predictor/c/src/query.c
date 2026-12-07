#include "app.h"

void cmd_query(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap) {
    (void)hist;
    int extra = ntokens - 1;
    if (extra != 1 && extra != 2) {
        append_line(out, cap, "ERR ARG_COUNT");
        return;
    }
    if (!is_id(tokens[1])) {
        append_line(out, cap, "ERR BAD_ID");
        return;
    }
    char status[16];
    snprintf(status, sizeof(status), "%s", "ALL");
    if (extra == 2) {
        if (!parse_status(tokens[2], status, sizeof(status))) {
            append_line(out, cap, "ERR BAD_STATUS");
            return;
        }
    }
    int rows = 0;
    for (int i = 0; i < store->fixture_count; i += 1) {
        const Fixture *fixture = &store->fixtures[i];
        if (strcmp(fixture->sport, tokens[1]) != 0) {
            continue;
        }
        if (strcmp(status, "PENDING") == 0 && fixture->evaluated) {
            continue;
        }
        if (strcmp(status, "EVALUATED") == 0 && !fixture->evaluated) {
            continue;
        }
        rows += 1;
    }
    append_line(out, cap, "QUERY %d", rows);
    for (int i = 0; i < store->fixture_count; i += 1) {
        const Fixture *fixture = &store->fixtures[i];
        if (strcmp(fixture->sport, tokens[1]) != 0) {
            continue;
        }
        if (strcmp(status, "PENDING") == 0 && fixture->evaluated) {
            continue;
        }
        if (strcmp(status, "EVALUATED") == 0 && !fixture->evaluated) {
            continue;
        }
        const char *flag = fixture->evaluated ? "E" : "P";
        const char *pick = fixture->has_pred ? fixture->pick : "DASH";
        const char *actual = fixture->evaluated ? fixture->actual : "DASH";
        append_line(out, cap, "FIX %s %s %s %s %s %s", fixture->fid, fixture->home,
            fixture->away, flag, pick, actual);
    }
}
