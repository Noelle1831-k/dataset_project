#include "common.hpp"

using namespace std;
using namespace engine;

static bool matches(const Record &record, const FilterOptions &options) {
    i64 score = record.score();
    if (options.has_risk && record.risk() != options.risk) return false;
    if (options.has_min && score < options.min_score) return false;
    if (options.has_max && score > options.max_score) return false;
    return true;
}

static bool before_record(const Record &left, const Record &right) {
    i64 left_score = left.score();
    i64 right_score = right.score();
    if (left_score != right_score) return left_score > right_score;
    return left.ident < right.ident;
}

vector<Record> engine::search_select(const vector<Record> &records,
                                     const FilterOptions &options) {
    vector<Record> candidates;
    for (const Record &record : records) {
        if (matches(record, options)) candidates.push_back(record);
    }
    sort(candidates.begin(), candidates.end(), before_record);
    if (options.top <= 0) return {};
    if (static_cast<size_t>(options.top) < candidates.size()) {
        candidates.resize(static_cast<size_t>(options.top));
    }
    return candidates;
}
