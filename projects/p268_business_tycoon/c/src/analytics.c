#include "app.h"

static int cmp_skill(const void *left, const void *right) {
    ll a = *(const ll *)left;
    ll b = *(const ll *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void skill_profile(const State *state, ll *mean, ll *median, ll *low, ll *high, ll *stars) {
    ll values[MAX_EMPLOYEES];
    int count = 0;
    int i = 0;
    ll total = 0;
    ll star_count = 0;
    for (i = 0; i < state->emp_count; i++) {
        values[count] = state->employees[i].skill;
        count += 1;
    }
    *mean = 0;
    *median = 0;
    *low = 0;
    *high = 0;
    *stars = 0;
    if (count == 0) {
        return;
    }
    qsort(values, (size_t)count, sizeof(ll), cmp_skill);
    for (i = 0; i < count; i++) {
        total += values[i];
        if (values[i] >= 90) {
            star_count += 1;
        }
    }
    *mean = total / count;
    *median = values[(count - 1) / 2];
    *low = values[0];
    *high = values[count - 1];
    *stars = star_count;
}

int state_line(State *state, const Tokens *toks, Buffer *out) {
    if (!need(toks, 1)) {
        return 0;
    }
    buf_add(out, "STATE cash=%lld cap=%lld tick=%lld emps=%d skus=%d stock=%lld mkt=%lld level=%lld profit=%lld",
            state->cash, state->capacity, state->tick, state->emp_count, state->sku_count,
            state_stock_total(state), state->marketing, state_level(state), state->profit);
    return 1;
}

int stats_line(State *state, const Tokens *toks, Buffer *out) {
    ll mean = 0;
    ll median = 0;
    ll low = 0;
    ll high = 0;
    ll stars = 0;
    ll stock = 0;
    ll basis = 0;
    ll util = 0;
    if (!need(toks, 1)) {
        return 0;
    }
    skill_profile(state, &mean, &median, &low, &high, &stars);
    stock = state_stock_total(state);
    basis = state_basis_total(state);
    if (state->capacity > 0) {
        util = stock * 100 / state->capacity;
    }
    buf_add(out, "STATS cash=%lld revenue=%lld profit=%lld payroll=%lld emps=%d skus=%d stock=%lld basis=%lld avg_skill=%lld median_skill=%lld min_skill=%lld max_skill=%lld stars=%lld util=%lld mkt=%lld level=%lld tick=%lld",
            state->cash, state->revenue, state->profit, state_payroll(state), state->emp_count,
            state->sku_count, stock, basis, mean, median, low, high, stars, util,
            state->marketing, state_level(state), state->tick);
    return 1;
}
