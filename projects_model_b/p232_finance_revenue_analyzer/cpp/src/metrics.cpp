#include "common.hpp"
using namespace std;

namespace engine {
vector<string> met_render_filter(const vector<Source>& rows) {
    vector<string> lines;
    for (const Source& item : rows) {
        lines.push_back("SRC " + item.id + " " + item.category + " " +
                        to_string(item.revenue) + " " + to_string(item.target) + " " +
                        to_string(dom_attainment(item)));
    }
    lines.push_back("COUNT=" + to_string(rows.size()));
    return lines;
}

vector<string> met_render_report(const vector<Source>& sources) {
    vector<i64> values;
    i64 total = 0;
    i64 target = 0;
    i64 on_target = 0;
    for (const Source& item : sources) {
        values.push_back(item.revenue);
        total += item.revenue;
        target += item.target;
        if (dom_over_target(item)) ++on_target;
    }
    sort(values.begin(), values.end());
    size_t count = values.size();
    i64 mean = count ? total / static_cast<i64>(count) : 0;
    i64 median = 0;
    if (count % 2 == 1) {
        median = values[count / 2];
    } else if (count > 0) {
        median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    size_t p90_index = count ? static_cast<size_t>((9 * static_cast<i64>(count) + 9) / 10 - 1) : 0;
    i64 p90 = count ? values[p90_index] : 0;
    i64 outliers = 0;
    for (i64 value : values) {
        if (value > mean * 2) ++outliers;
    }
    i64 bps = target > 0 ? total * 10000 / target : 0;
    i64 below = static_cast<i64>(count) - on_target;
    vector<Source> leaders = srch_top(sources, 1);
    string top = leaders.empty() ? "-" : leaders[0].id + ":" + to_string(leaders[0].revenue);
    return {"SOURCES=" + to_string(count), "TOTAL=" + to_string(total),
            "TARGET=" + to_string(target), "ATTAIN_BPS=" + to_string(bps),
            "MEAN=" + to_string(mean), "MEDIAN=" + to_string(median),
            "P90=" + to_string(p90), "OUTLIERS=" + to_string(outliers),
            "ON_TARGET=" + to_string(on_target), "BELOW_TARGET=" + to_string(below),
            "TOP=" + top};
}
}
