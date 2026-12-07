#include "app.h"

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

int median_weight(const Suite *suite) {
    if (suite->case_count == 0) {
        return 0;
    }
    int weights[MAX_CASES];
    for (int i = 0; i < suite->case_count; i++) {
        weights[i] = suite->cases[i].weight;
    }
    qsort(weights, (size_t)suite->case_count, sizeof(int), cmp_int);
    int n = suite->case_count;
    if (n % 2 == 1) {
        return weights[n / 2];
    }
    return (weights[n / 2 - 1] + weights[n / 2]) / 2;
}

void op_stats(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n != 3) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    int counts[4] = {0, 0, 0, 0};
    int sumw = 0;
    for (int i = 0; i < suite->case_count; i++) {
        counts[suite->cases[i].kind] += 1;
        sumw += suite->cases[i].weight;
    }
    int total = suite->case_count;
    int mean = 0;
    if (total > 0) {
        mean = sumw / total;
    }
    int present = 0;
    for (int i = 0; i < 4; i++) {
        if (counts[i] > 0) {
            present += 1;
        }
    }
    snprintf(out, OUT_CAP, "STATS %s %d %d %d %d %d %d %d %d %d", suite->name, total, sumw, mean,
             median_weight(suite), counts[0], counts[1], counts[2], counts[3], present * 2500);
}

void csv_line(const Case *c, char *out, size_t cap) {
    char piece[32];
    snprintf(out, cap, "%s,%s,%d,", c->cid, kind_name(c->kind), c->weight);
    for (int i = 0; i < c->arity; i++) {
        if (i > 0) {
            append_str(out, cap, " ");
        }
        snprintf(piece, sizeof(piece), "%d", c->args[i]);
        append_str(out, cap, piece);
    }
    snprintf(piece, sizeof(piece), ",%d", c->expected);
    append_str(out, cap, piece);
}

void json_line(const Case *c, char *out, size_t cap) {
    char piece[32];
    snprintf(out, cap, "{\"id\":\"%s\",\"kind\":\"%s\",\"weight\":%d,\"args\":[", c->cid, kind_name(c->kind), c->weight);
    for (int i = 0; i < c->arity; i++) {
        if (i > 0) {
            append_str(out, cap, ",");
        }
        snprintf(piece, sizeof(piece), "%d", c->args[i]);
        append_str(out, cap, piece);
    }
    snprintf(piece, sizeof(piece), "],\"expected\":%d}", c->expected);
    append_str(out, cap, piece);
}

void op_export(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n != 4) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    const char *mode = tokens[3];
    if (strcmp(mode, "CSV") != 0 && strcmp(mode, "JSON") != 0) {
        strcpy(out, "ERR MODE");
        return;
    }
    const Case *rows[MAX_CASES];
    int count = 0;
    sort_cases(suite, -1, 0, rows, &count);
    out[0] = '\0';
    snprintf(out, OUT_CAP, "BEGIN %s %s\n", mode, suite->name);
    char line[96];
    for (int i = 0; i < count; i++) {
        if (strcmp(mode, "CSV") == 0) {
            csv_line(rows[i], line, sizeof(line));
        } else {
            json_line(rows[i], line, sizeof(line));
        }
        append_str(out, OUT_CAP, line);
        append_str(out, OUT_CAP, "\n");
    }
    snprintf(line, sizeof(line), "END %s %d", mode, count);
    append_str(out, OUT_CAP, line);
}
