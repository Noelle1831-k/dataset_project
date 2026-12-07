#include "common.hpp"

using namespace std;
using namespace engine;

Expense engine::build_expense(const string &ident, const string &category, i64 amount) {
    if (ident.empty() || category.empty() || amount < 0) {
        throw ProtocolError("BAD_ARG");
    }
    return Expense{ident, category, amount};
}

Budget engine::build_budget(const string &category, i64 limit) {
    if (category.empty() || limit < 0) {
        throw ProtocolError("BAD_ARG");
    }
    return Budget{category, limit};
}

string engine::classify(i64 spend, i64 limit) {
    if (limit < 0) {
        return "UNBUDGETED";
    }
    if (spend < limit) {
        return "UNDER";
    }
    if (spend == limit) {
        return "EXACT";
    }
    return "OVER";
}

CategoryRow engine::project_row(const string &category, i64 spend, i64 limit) {
    CategoryRow row;
    row.category = category;
    row.spend = spend;
    row.limit = limit;
    row.remaining = limit < 0 ? 0 : limit - spend;
    row.status = classify(spend, limit);
    return row;
}

i64 engine::overrun(i64 spend, i64 limit) {
    if (limit >= 0 && spend > limit) {
        return spend - limit;
    }
    return 0;
}
