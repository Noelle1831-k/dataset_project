#include "app.h"

int id_num(const char *cid) {
    if (cid == NULL || cid[0] != 'C') {
        return 0;
    }
    int val = 0;
    for (int i = 1; cid[i] != '\0'; i++) {
        char ch = cid[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        val = val * 10 + (ch - '0');
    }
    return val;
}

bool case_less(const Case *a, const Case *b) {
    if (a->weight != b->weight) {
        return a->weight > b->weight;
    }
    return id_num(a->cid) < id_num(b->cid);
}

void sort_cases(const Suite *suite, int kind_filter, int min_weight, const Case *rows[], int *count) {
    int k = 0;
    for (int i = 0; i < suite->case_count; i++) {
        const Case *c = &suite->cases[i];
        if (kind_filter >= 0 && c->kind != kind_filter) {
            continue;
        }
        if (c->weight < min_weight) {
            continue;
        }
        rows[k] = c;
        k += 1;
    }
    for (int i = 1; i < k; i++) {
        const Case *key = rows[i];
        int j = i - 1;
        while (j >= 0 && case_less(key, rows[j])) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    *count = k;
}

void format_case(const Case *c, char *out, size_t cap) {
    char piece[32];
    out[0] = '\0';
    snprintf(piece, sizeof(piece), "CASE %s %s %d", c->cid, kind_name(c->kind), c->weight);
    append_str(out, cap, piece);
    for (int i = 0; i < c->arity; i++) {
        snprintf(piece, sizeof(piece), " %d", c->args[i]);
        append_str(out, cap, piece);
    }
    append_str(out, cap, " => ");
    snprintf(piece, sizeof(piece), "%d", c->expected);
    append_str(out, cap, piece);
}

void op_top(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n != 4) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    int k = 0;
    if (!parse_int(tokens[3], &k)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (k < 1 || k > 10000) {
        strcpy(out, "ERR ARG");
        return;
    }
    const Case *rows[MAX_CASES];
    int count = 0;
    sort_cases(suite, -1, 0, rows, &count);
    out[0] = '\0';
    char line[64];
    int shown = 0;
    for (int i = 0; i < count; i++) {
        if (shown >= k) {
            break;
        }
        shown += 1;
        snprintf(line, sizeof(line), "RANK %d %s %s %d", shown, rows[i]->cid, kind_name(rows[i]->kind), rows[i]->weight);
        append_str(out, OUT_CAP, line);
        if (i + 1 < count && shown < k) {
            append_str(out, OUT_CAP, "\n");
        }
    }
    if (shown > 0) {
        append_str(out, OUT_CAP, "\n");
    }
    snprintf(line, sizeof(line), "END TOP %d", shown);
    append_str(out, OUT_CAP, line);
}
