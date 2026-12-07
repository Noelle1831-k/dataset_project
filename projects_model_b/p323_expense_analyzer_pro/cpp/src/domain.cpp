#include "common.hpp"

using namespace std;

namespace engine {

Expense make_expense(i64 rid, const string &category, i64 cents, i64 day) {
    Expense rec;
    rec.rid = rid;
    rec.category = category;
    rec.cents = cents;
    rec.day = day;
    return rec;
}

i64 utilization(i64 spent, i64 budget) {
    if (budget <= 0) {
        return 0;
    }
    return spent * 10000 / budget;
}

string status_for(i64 spent, i64 budget) {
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

string alert_level(i64 util_bps) {
    if (util_bps >= 9000) {
        return "CRITICAL";
    }
    if (util_bps >= 7500) {
        return "WARN";
    }
    return "";
}

Scope default_scope() {
    Scope scope{false, "", DAY_MIN, DAY_MAX, 0, AMOUNT_MAX, 30};
    return scope;
}

bool in_scope(const Expense &rec, const Scope &scope) {
    if (scope.has_category && rec.category != scope.category) {
        return false;
    }
    if (rec.day < scope.day_min || rec.day > scope.day_max) {
        return false;
    }
    return rec.cents >= scope.min_cents && rec.cents <= scope.max_cents;
}

}  // namespace engine
