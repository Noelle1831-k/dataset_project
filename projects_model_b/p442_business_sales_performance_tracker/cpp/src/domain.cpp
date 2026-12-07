#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::dom_build(const string& id, const string& rep, const string& region,
                       i64 amount, Sale& out) {
    if (amount < 0 || amount > kAmountMax) return false;
    Sale sale;
    sale.id = id;
    sale.rep = rep;
    sale.region = region;
    sale.amount = amount;
    sale.closed = false;
    out = sale;
    return true;
}

bool engine::dom_goal_ok(i64 target) {
    return target >= 1 && target <= kTargetMax;
}

i64 engine::dom_median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

void engine::dom_close(Sale& sale) {
    sale.closed = true;
}
