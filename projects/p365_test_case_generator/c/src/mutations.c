#include "app.h"

static bool read_weight(const char *tok, int *out) {
    int w = 0;
    if (!parse_int(tok, &w)) {
        return false;
    }
    if (w < 1 || w > MAX_WEIGHT) {
        return false;
    }
    *out = w;
    return true;
}

static int floor_div2(int total) {
    int q = total / 2;
    int r = total % 2;
    if (total < 0 && r != 0) {
        q -= 1;
    }
    return q;
}

static int gen_point(const Suite *suite, int i, int j) {
    int mid = floor_div2(suite->lo + suite->hi);
    int up = floor_div2(suite->lo + suite->hi + 1);
    int spread = suite->hi - suite->lo;
    int step = spread / 7;
    if (step < 1) {
        step = 1;
    }
    int base[8] = {suite->lo, suite->hi, 0, mid, up, suite->lo + step, suite->hi - step, -step};
    int v = base[(i * 3 + j * 5 + spread) % 8];
    v += (i % 3) - 1;
    if (v < suite->lo) {
        v = suite->lo;
    }
    if (v > suite->hi) {
        v = suite->hi;
    }
    return v;
}

void op_suite(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n != 5) {
        strcpy(out, "ERR ARG");
        return;
    }
    const char *name = tokens[1];
    if (!valid_name(name)) {
        strcpy(out, "ERR ARG");
        return;
    }
    int arity = 0;
    if (!parse_int(tokens[2], &arity) || arity < 1 || arity > MAX_ARITY) {
        strcpy(out, "ERR ARG");
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_range(tokens[3], tokens[4], &lo, &hi)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (store_find(store, name) != NULL) {
        strcpy(out, "ERR DUP");
        return;
    }
    Suite suite;
    memset(&suite, 0, sizeof(suite));
    snprintf(suite.name, sizeof(suite.name), "%s", name);
    suite.arity = arity;
    suite.lo = lo;
    suite.hi = hi;
    suite.next_id = 1;
    if (!store_put(store, &suite)) {
        strcpy(out, "ERR CAP");
        return;
    }
    snprintf(out, OUT_CAP, "OK SUITE %s %d %d %d", name, arity, lo, hi);
}

void op_add(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n < 4) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    int kind = parse_kind(tokens[2]);
    if (kind < 0) {
        strcpy(out, "ERR KIND");
        return;
    }
    int weight = 0;
    if (!read_weight(tokens[3], &weight)) {
        strcpy(out, "ERR WEIGHT");
        return;
    }
    int args[MAX_ARITY] = {0, 0, 0, 0};
    if (!parse_vector(tokens, 4, n, suite->arity, args)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (suite->case_count >= MAX_CASES) {
        strcpy(out, "ERR CAP");
        return;
    }
    Case c;
    case_fill(&c, suite->next_id, kind, weight, args, suite->arity);
    suite->cases[suite->case_count] = c;
    suite->case_count += 1;
    suite->next_id += 1;
    snprintf(out, OUT_CAP, "OK ADD %s", c.cid);
}

void op_upd(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n < 4) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    Case *c = suite_find(suite, tokens[2]);
    if (c == NULL) {
        strcpy(out, "ERR ID");
        return;
    }
    int kind = parse_kind(tokens[3]);
    if (kind < 0) {
        strcpy(out, "ERR KIND");
        return;
    }
    if (n < 5) {
        strcpy(out, "ERR ARG");
        return;
    }
    int weight = 0;
    if (!read_weight(tokens[4], &weight)) {
        strcpy(out, "ERR WEIGHT");
        return;
    }
    int args[MAX_ARITY] = {0, 0, 0, 0};
    if (!parse_vector(tokens, 5, n, suite->arity, args)) {
        strcpy(out, "ERR ARG");
        return;
    }
    c->kind = kind;
    c->weight = weight;
    c->arity = suite->arity;
    for (int i = 0; i < suite->arity; i++) {
        c->args[i] = args[i];
    }
    c->expected = expect_of(args, suite->arity);
    snprintf(out, OUT_CAP, "OK UPD %s", c->cid);
}

void op_del(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n != 3) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    int idx = -1;
    for (int i = 0; i < suite->case_count; i++) {
        if (strcmp(suite->cases[i].cid, tokens[2]) == 0) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        strcpy(out, "ERR ID");
        return;
    }
    for (int i = idx; i + 1 < suite->case_count; i++) {
        suite->cases[i] = suite->cases[i + 1];
    }
    suite->case_count -= 1;
    snprintf(out, OUT_CAP, "OK DEL %s", tokens[2]);
}

void op_gen(Store *store, char tokens[][MAX_TOKEN], int n, char *out) {
    if (n != 4) {
        strcpy(out, "ERR ARG");
        return;
    }
    Suite *suite = store_find(store, tokens[1]);
    if (suite == NULL) {
        strcpy(out, "ERR SUITE");
        return;
    }
    int kind = parse_kind(tokens[2]);
    if (kind < 0) {
        strcpy(out, "ERR KIND");
        return;
    }
    int count = 0;
    if (!parse_int(tokens[3], &count) || count < 1 || count > MAX_GEN) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (suite->case_count + count > MAX_CASES) {
        strcpy(out, "ERR CAP");
        return;
    }
    for (int i = 0; i < count; i++) {
        int args[MAX_ARITY] = {0, 0, 0, 0};
        for (int j = 0; j < suite->arity; j++) {
            args[j] = gen_point(suite, i, j);
        }
        Case c;
        case_fill(&c, suite->next_id, kind, 1000 + (i * 375) % 4000, args, suite->arity);
        suite->cases[suite->case_count] = c;
        suite->case_count += 1;
        suite->next_id += 1;
    }
    snprintf(out, OUT_CAP, "OK GEN %d", count);
}
