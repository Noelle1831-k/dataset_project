#include "common.h"

void dom_make(int64_t rid, const char *category, int64_t cents, int64_t day, Expense *out) {
    out->rid = rid;
    snprintf(out->category, CAT_MAX, "%s", category);
    out->cents = cents;
    out->day = day;
}

int64_t dom_utilization(int64_t spent, int64_t budget) {
    if (budget <= 0) {
        return 0;
    }
    return spent * 10000 / budget;
}

const char *dom_status_for(int64_t spent, int64_t budget) {
    if (budget <= 0) {
        return "NOBUDGET";
    }
    if (spent > budget) {
        return "OVER";
    }
    if (spent == budget) {
        return "EXACT";
    }
    return "UNDER";
}

const char *dom_alert_level(int64_t util_bps) {
    if (util_bps >= 9000) {
        return "CRITICAL";
    }
    if (util_bps >= 7500) {
        return "WARN";
    }
    return NULL;
}

void dom_default_scope(Scope *scope) {
    scope->has_category = 0;
    scope->category[0] = '\0';
    scope->day_min = DAY_MIN;
    scope->day_max = DAY_MAX;
    scope->min_cents = 0;
    scope->max_cents = AMOUNT_MAX;
    scope->horizon = 30;
}

bool dom_in_scope(const Expense *rec, const Scope *scope) {
    if (scope->has_category && strcmp(rec->category, scope->category) != 0) {
        return false;
    }
    if (rec->day < scope->day_min || rec->day > scope->day_max) {
        return false;
    }
    return rec->cents >= scope->min_cents && rec->cents <= scope->max_cents;
}
