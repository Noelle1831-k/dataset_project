#include "app.h"

int hire(State *state, const Tokens *toks, Buffer *out) {
    ll id = 0;
    ll skill = 0;
    ll salary = 0;
    char name[32];
    Employee *emp = NULL;
    if (!need(toks, 5)) {
        return 0;
    }
    if (!arg_range(toks, 1, 1, 999999, &id)) {
        return 0;
    }
    if (!get_word(toks, 2, 0, name, MAX_NAME + 1)) {
        return 0;
    }
    if (!arg_range(toks, 3, 0, 100, &skill)) {
        return 0;
    }
    if (!arg_range(toks, 4, 0, SALARY_CAP, &salary)) {
        return 0;
    }
    if (state_find_emp(state, (int)id) >= 0) {
        return fail("DUPLICATE");
    }
    if (state->emp_count >= MAX_EMPLOYEES) {
        return fail("LIMIT");
    }
    emp = &state->employees[state->emp_count];
    emp->id = (int)id;
    snprintf(emp->name, sizeof(emp->name), "%s", name);
    emp->skill = skill;
    emp->salary = salary;
    state->emp_count += 1;
    buf_add(out, "OK HIRE %d", (int)id);
    return 1;
}

int fire(State *state, const Tokens *toks, Buffer *out) {
    ll id = 0;
    int index = 0;
    int i = 0;
    if (!need(toks, 2)) {
        return 0;
    }
    if (!arg_int(toks, 1, &id)) {
        return 0;
    }
    index = state_find_emp(state, (int)id);
    if (index < 0) {
        return fail("NOT_FOUND");
    }
    for (i = index; i + 1 < state->emp_count; i++) {
        state->employees[i] = state->employees[i + 1];
    }
    state->emp_count -= 1;
    buf_add(out, "OK FIRE %d", (int)id);
    return 1;
}

int payraise(State *state, const Tokens *toks, Buffer *out) {
    ll id = 0;
    ll pct = 0;
    ll updated = 0;
    int index = 0;
    if (!need(toks, 3)) {
        return 0;
    }
    if (!arg_int(toks, 1, &id)) {
        return 0;
    }
    if (!arg_range(toks, 2, 0, 100, &pct)) {
        return 0;
    }
    index = state_find_emp(state, (int)id);
    if (index < 0) {
        return fail("NOT_FOUND");
    }
    updated = state->employees[index].salary * (100 + pct) / 100;
    if (updated > SALARY_CAP) {
        return fail("DOMAIN");
    }
    state->employees[index].salary = updated;
    buf_add(out, "OK RAISE %d %lld", (int)id, updated);
    return 1;
}

int buy(State *state, const Tokens *toks, Buffer *out) {
    char sku[16];
    ll qty = 0;
    ll unit = 0;
    ll total = 0;
    int index = 0;
    SkuRec *rec = NULL;
    if (!need(toks, 4)) {
        return 0;
    }
    if (!get_word(toks, 1, 1, sku, MAX_SKU + 1)) {
        return 0;
    }
    if (!arg_range(toks, 2, 1, QTY_CAP, &qty)) {
        return 0;
    }
    if (!arg_range(toks, 3, 0, PRICE_CAP, &unit)) {
        return 0;
    }
    total = qty * unit;
    if (total > state->cash) {
        return fail("FUNDS");
    }
    if (state_stock_total(state) + qty > state->capacity) {
        return fail("CAPACITY");
    }
    index = state_find_sku(state, sku);
    if (index < 0) {
        if (state->sku_count >= MAX_SKUS) {
            return fail("LIMIT");
        }
        index = state->sku_count;
        state->skus[index].qty = 0;
        state->skus[index].price = 0;
        state->skus[index].basis = 0;
        snprintf(state->skus[index].sku, sizeof(state->skus[index].sku), "%s", sku);
        state->sku_count += 1;
    }
    rec = &state->skus[index];
    rec->qty += qty;
    rec->basis += total;
    state->cash -= total;
    buf_add(out, "OK BUY %s %lld %lld", sku, qty, total);
    return 1;
}

int price(State *state, const Tokens *toks, Buffer *out) {
    char sku[16];
    ll amount = 0;
    int index = 0;
    if (!need(toks, 3)) {
        return 0;
    }
    if (!get_word(toks, 1, 1, sku, MAX_SKU + 1)) {
        return 0;
    }
    if (!arg_range(toks, 2, 0, PRICE_CAP, &amount)) {
        return 0;
    }
    index = state_find_sku(state, sku);
    if (index < 0) {
        return fail("NOT_FOUND");
    }
    state->skus[index].price = amount;
    buf_add(out, "OK PRICE %s %lld", sku, amount);
    return 1;
}

int sell(State *state, const Tokens *toks, Buffer *out) {
    char sku[16];
    ll qty = 0;
    ll before = 0;
    ll revenue = 0;
    ll removed = 0;
    int index = 0;
    SkuRec *rec = NULL;
    if (!need(toks, 3)) {
        return 0;
    }
    if (!get_word(toks, 1, 1, sku, MAX_SKU + 1)) {
        return 0;
    }
    if (!arg_range(toks, 2, 1, QTY_CAP, &qty)) {
        return 0;
    }
    index = state_find_sku(state, sku);
    if (index < 0) {
        return fail("NOT_FOUND");
    }
    rec = &state->skus[index];
    before = rec->qty;
    if (before < qty) {
        return fail("STOCK");
    }
    revenue = qty * rec->price;
    removed = rec->basis * qty / before;
    rec->basis -= removed;
    rec->qty = before - qty;
    if (rec->qty == 0) {
        rec->basis = 0;
    }
    state->cash += revenue;
    state->revenue += revenue;
    state->profit += revenue - removed;
    buf_add(out, "OK SELL %s %lld %lld", sku, qty, revenue);
    return 1;
}

int market(State *state, const Tokens *toks, Buffer *out) {
    ll budget = 0;
    if (!need(toks, 2)) {
        return 0;
    }
    if (!arg_range(toks, 1, 0, PRICE_CAP, &budget)) {
        return 0;
    }
    if (budget > state->cash) {
        return fail("FUNDS");
    }
    state->cash -= budget;
    state->marketing += budget;
    buf_add(out, "OK MARKET %lld %lld", budget, state_level(state));
    return 1;
}

int step(State *state, const Tokens *toks, Buffer *out) {
    ll ticks = 0;
    ll salaries = 0;
    ll revenue = 0;
    ll i = 0;
    int order[MAX_SKUS];
    int count = 0;
    if (!need(toks, 2)) {
        return 0;
    }
    if (!arg_range(toks, 1, 1, STEP_CAP, &ticks)) {
        return 0;
    }
    salaries = state_payroll(state);
    if (salaries * ticks > state->cash) {
        return fail("FUNDS");
    }
    while (i < ticks) {
        int k = 0;
        state->cash -= salaries;
        state->tick += 1;
        state->marketing = state->marketing * 9 / 10;
        count = state_sku_order(state, order, MAX_SKUS);
        while (k < count) {
            SkuRec *rec = &state->skus[order[k]];
            ll level = state_level(state);
            ll demand = 0;
            ll money = 0;
            ll removed = 0;
            k += 1;
            if (rec->qty <= 0 || rec->price <= 0) {
                continue;
            }
            demand = 1 + level;
            if (demand > rec->qty) {
                demand = rec->qty;
            }
            money = demand * rec->price;
            removed = rec->basis * demand / rec->qty;
            rec->basis -= removed;
            rec->qty -= demand;
            if (rec->qty == 0) {
                rec->basis = 0;
            }
            state->cash += money;
            state->revenue += money;
            state->profit += money - removed;
            revenue += money;
        }
        i += 1;
    }
    buf_add(out, "OK STEP %lld %lld %lld %lld", ticks, state->tick, state->cash, revenue);
    return 1;
}
