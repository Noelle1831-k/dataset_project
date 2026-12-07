#include "app.h"

static const State *g_query_state = NULL;

static int cmp_skill_rank(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    const Employee *ea = &g_query_state->employees[a];
    const Employee *eb = &g_query_state->employees[b];
    if (ea->skill != eb->skill) {
        if (ea->skill > eb->skill) {
            return -1;
        }
        return 1;
    }
    if (ea->id < eb->id) {
        return -1;
    }
    if (ea->id > eb->id) {
        return 1;
    }
    return 0;
}

static int cmp_sku_level(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    ll qa = g_query_state->skus[a].qty;
    ll qb = g_query_state->skus[b].qty;
    if (qa < qb) {
        return -1;
    }
    if (qa > qb) {
        return 1;
    }
    return strcmp(g_query_state->skus[a].sku, g_query_state->skus[b].sku);
}

static void emp_line(const Employee *rec, Buffer *out) {
    buf_add(out, "EMP %d %s %lld %lld", rec->id, rec->name, rec->skill, rec->salary);
}

static int list_employees(State *state, Buffer *out) {
    int ids[MAX_EMPLOYEES];
    int count = state_emp_ids(state, ids, MAX_EMPLOYEES);
    int i = 0;
    while (i < count) {
        int index = state_find_emp(state, ids[i]);
        if (index >= 0) {
            emp_line(&state->employees[index], out);
        }
        i += 1;
    }
    buf_add(out, "END %d", count);
    return 1;
}

static int list_inventory(State *state, Buffer *out) {
    int order[MAX_SKUS];
    int count = state_sku_order(state, order, MAX_SKUS);
    int i = 0;
    while (i < count) {
        SkuRec *rec = &state->skus[order[i]];
        ll avg = 0;
        if (rec->qty > 0) {
            avg = rec->basis / rec->qty;
        }
        buf_add(out, "INV %s %lld %lld %lld", rec->sku, rec->qty, rec->price, avg);
        i += 1;
    }
    buf_add(out, "END %d", count);
    return 1;
}

static int show_sku(State *state, const Tokens *toks, Buffer *out) {
    char key[16];
    int index = 0;
    ll avg = 0;
    SkuRec *rec = NULL;
    if (!get_word(toks, 2, 1, key, MAX_SKU + 1)) {
        return 0;
    }
    index = state_find_sku(state, key);
    if (index < 0) {
        return fail("NOT_FOUND");
    }
    rec = &state->skus[index];
    if (rec->qty > 0) {
        avg = rec->basis / rec->qty;
    }
    buf_add(out, "SKU %s %lld %lld %lld %lld", key, rec->qty, rec->price, avg, rec->basis);
    return 1;
}

static int strong_employees(State *state, const Tokens *toks, Buffer *out) {
    ll floor = 0;
    int rows[MAX_EMPLOYEES];
    int count = 0;
    int i = 0;
    int emitted = 0;
    if (!need(toks, 3)) {
        return 0;
    }
    if (!arg_range(toks, 2, 0, 100, &floor)) {
        return 0;
    }
    for (i = 0; i < state->emp_count; i++) {
        if (state->employees[i].skill >= floor) {
            rows[count] = i;
            count += 1;
        }
    }
    g_query_state = state;
    qsort(rows, (size_t)count, sizeof(int), cmp_skill_rank);
    g_query_state = NULL;
    i = 0;
    while (i < count) {
        emp_line(&state->employees[rows[i]], out);
        emitted += 1;
        i += 1;
    }
    buf_add(out, "END %d", emitted);
    return 1;
}

static int low_stock(State *state, const Tokens *toks, Buffer *out) {
    ll limit = 0;
    int rows[MAX_SKUS];
    int count = 0;
    int i = 0;
    if (!need(toks, 3)) {
        return 0;
    }
    if (!arg_range(toks, 2, 0, QTY_CAP, &limit)) {
        return 0;
    }
    for (i = 0; i < state->sku_count; i++) {
        if (state->skus[i].qty <= limit) {
            rows[count] = i;
            count += 1;
        }
    }
    g_query_state = state;
    qsort(rows, (size_t)count, sizeof(int), cmp_sku_level);
    g_query_state = NULL;
    i = 0;
    while (i < count) {
        buf_add(out, "LOW %s %lld", state->skus[rows[i]].sku, state->skus[rows[i]].qty);
        i += 1;
    }
    buf_add(out, "END %d", count);
    return 1;
}

int query(State *state, const Tokens *toks, Buffer *out) {
    char sub[16];
    int length = 0;
    int i = 0;
    if (toks->count < 2) {
        return fail("SYNTAX");
    }
    snprintf(sub, sizeof(sub), "%s", toks->items[1]);
    length = (int)strlen(sub);
    while (i < length) {
        if (sub[i] >= 'a' && sub[i] <= 'z') {
            sub[i] = (char)(sub[i] - 32);
        }
        i += 1;
    }
    if (strcmp(sub, "EMP") == 0) {
        if (!need(toks, 2)) {
            return 0;
        }
        return list_employees(state, out);
    }
    if (strcmp(sub, "INV") == 0) {
        if (!need(toks, 2)) {
            return 0;
        }
        return list_inventory(state, out);
    }
    if (strcmp(sub, "SKU") == 0) {
        if (!need(toks, 3)) {
            return 0;
        }
        return show_sku(state, toks, out);
    }
    if (strcmp(sub, "EMPMIN") == 0) {
        return strong_employees(state, toks, out);
    }
    if (strcmp(sub, "LOWSTOCK") == 0) {
        return low_stock(state, toks, out);
    }
    return fail("UNKNOWN");
}
