#include "common.hpp"

using namespace std;
using namespace engine;

static bool rowLess(const RankRow &left, const RankRow &right) {
    i64 leftAbs = llabs(left.coeff);
    i64 rightAbs = llabs(right.coeff);
    if (leftAbs != rightAbs) {
        return leftAbs > rightAbs;
    }
    if (left.coeff != right.coeff) {
        return left.coeff > right.coeff;
    }
    return left.ident < right.ident;
}

RankResult engine::rankCandidates(const OperationEngine &engine,
                                  const Series &anchor, const string &method,
                                  i64 limit, const string *group) {
    RankResult result;
    vector<RankRow> rows;
    vector<Series> candidates = engine.all();
    for (const Series &item : candidates) {
        if (item.ident == anchor.ident) {
            continue;
        }
        if (group != nullptr && item.group != *group) {
            continue;
        }
        if (!isEligiblePair(anchor, item)) {
            continue;
        }
        try {
            i64 coeff = correlateBasis(anchor.samples, item.samples, method);
            rows.push_back(RankRow{item.ident, coeff});
        } catch (const ProtocolError &error) {
            if (error.code != "ZERO_VAR") {
                throw;
            }
        }
    }
    sort(rows.begin(), rows.end(), rowLess);
    if (rows.empty()) {
        result.status = Status::Empty;
        return result;
    }
    result.status = Status::Ok;
    i64 keep = min<i64>(limit, static_cast<i64>(rows.size()));
    result.rows.assign(rows.begin(), rows.begin() + static_cast<size_t>(keep));
    return result;
}
