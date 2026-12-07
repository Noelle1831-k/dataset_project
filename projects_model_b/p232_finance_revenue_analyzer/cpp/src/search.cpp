#include "common.hpp"
using namespace std;

namespace engine {
void srch_sort(vector<Source>& rows) {
    sort(rows.begin(), rows.end(), [](const Source& left, const Source& right) {
        if (left.revenue != right.revenue) return left.revenue > right.revenue;
        return left.id < right.id;
    });
}

vector<Source> srch_filter(const vector<Source>& sources,
                           const string& category, bool use_category,
                           i64 low, i64 high) {
    vector<Source> rows;
    for (const Source& item : sources) {
        if (item.revenue < low || item.revenue > high) continue;
        if (use_category && item.category != category) continue;
        rows.push_back(dom_clone(item));
    }
    srch_sort(rows);
    return rows;
}

vector<Source> srch_top(const vector<Source>& sources, size_t limit) {
    if (limit == 0) return {};
    vector<Source> rows = sources;
    srch_sort(rows);
    if (rows.size() > limit) rows.resize(limit);
    return rows;
}
}
