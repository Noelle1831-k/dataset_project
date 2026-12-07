#include "app.hpp"

using namespace std;

int metric_value(const Gradient &g, const string &metric) {
    if (metric == "stops") {
        return stop_count(g);
    }
    if (metric == "span") {
        return span_width(g);
    }
    if (metric == "alpha") {
        return g.opacity;
    }
    return mean_lum(g);
}

vector<RankRow> rank_rows(const Store &store, const string &flt, const string &metric) {
    vector<RankRow> rows;
    vector<string> ids = candidate_ids(store, flt);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Gradient *g = find_gradient(store, ids[i]);
        if (g == nullptr) {
            continue;
        }
        RankRow row;
        row.value = metric_value(*g, metric);
        row.gid = ids[i];
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.value != b.value) {
            return a.value > b.value;
        }
        return a.gid < b.gid;
    });
    return rows;
}

vector<string> handle_top(const Store &store, const vector<string> &args) {
    vector<string> out;
    if (args.size() < 2 || args.size() > 3) {
        out.push_back("ERR ARG");
        return out;
    }
    int k = 0;
    string metric;
    string flt = "all";
    if (!parse_int(args[0], k) || !in_range(k, 1, TOP_LIMIT)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (!pick_option(args[1], {"stops", "span", "alpha", "lum"}, metric)) {
        out.push_back("ERR METRIC");
        return out;
    }
    if (args.size() == 3 && !pick_option(args[2], {"all", "linear", "radial", "dark", "bright"}, flt)) {
        out.push_back("ERR FILTER");
        return out;
    }
    vector<RankRow> rows = rank_rows(store, flt, metric);
    int kept = (int)rows.size();
    if (kept > k) {
        kept = k;
    }
    out.push_back("TOP " + to_string(kept));
    for (int i = 0; i < kept; i += 1) {
        out.push_back(to_string(i + 1) + " " + rows[(size_t)i].gid + " " + to_string(rows[(size_t)i].value));
    }
    return out;
}
