#include "app.h"

void op_list(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n < 3 || n > 4) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    int kind = -1;
    if (n == 4) {
        kind = parse_kind(tokens[3]);
        if (kind < 0) {
            strcpy(out, "ERR KIND");
            return;
        }
    }
    const Case *rows[MAX_CASES];
    int count = 0;
    sort_cases(suite, kind, 0, rows, &count);
    out[0] = '\0';
    char line[80];
    for (int i = 0; i < count; i++) {
        format_case(rows[i], line, sizeof(line));
        append_str(out, OUT_CAP, line);
        append_str(out, OUT_CAP, "\n");
    }
    snprintf(line, sizeof(line), "END LIST %d", count);
    append_str(out, OUT_CAP, line);
}

void op_find(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n != 5) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    int kind = parse_kind(tokens[3]);
    if (kind < 0) {
        strcpy(out, "ERR KIND");
        return;
    }
    int minwt = 0;
    if (!parse_int(tokens[4], &minwt)) {
        strcpy(out, "ERR WEIGHT");
        return;
    }
    if (minwt < 0 || minwt > 10000) {
        strcpy(out, "ERR WEIGHT");
        return;
    }
    const Case *rows[MAX_CASES];
    int count = 0;
    sort_cases(suite, kind, minwt, rows, &count);
    out[0] = '\0';
    char line[80];
    for (int i = 0; i < count; i++) {
        format_case(rows[i], line, sizeof(line));
        append_str(out, OUT_CAP, line);
        append_str(out, OUT_CAP, "\n");
    }
    snprintf(line, sizeof(line), "END FIND %d", count);
    append_str(out, OUT_CAP, line);
}
