#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> metric_fail(const string &code) {
    return vector<string>{"ERR " + code};
}
}  // namespace

i64 engine::median_value(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::percentile_90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    i64 index = (90 * static_cast<i64>(values.size()) + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    return values[static_cast<size_t>(index)];
}

Summary engine::summarize(const Repository &repository) {
    Summary summary = repository.counts();
    vector<i64> totals;
    vector<i64> etas;
    map<string, i64> by_restaurant;
    for (const Menu &menu : repository.all_menus()) {
        if (menu.status == "DRAFT" || menu.status == "SCHEDULED") {
            summary.active += 1;
        }
        if (menu.status == "CONFIRMED") {
            summary.confirmed += 1;
            summary.revenue += menu.total_cents;
            totals.push_back(menu.total_cents);
            etas.push_back(menu.eta_min);
            by_restaurant[menu.rid] += menu.total_cents;
        }
    }
    summary.mean_total = summary.confirmed == 0
        ? 0 : summary.revenue / summary.confirmed;
    summary.median_total = median_value(totals);
    summary.p90_eta = percentile_90(etas);
    for (const auto &entry : by_restaurant) {
        if (entry.second > summary.top_revenue) {
            summary.top_rid = entry.first;
            summary.top_revenue = entry.second;
        }
    }
    return summary;
}

vector<string> engine::report_command(
    const Repository &repository, const map<string, string> &pairs) {
    string code;
    if (check_schema(pairs, {}, {}, code) != Status::Ok) {
        return metric_fail(code);
    }
    Summary data = summarize(repository);
    return {
        "OK REPORT restaurants=" + to_string(data.restaurants)
            + " dishes=" + to_string(data.dishes) + " menus=" + to_string(data.menus)
            + " active=" + to_string(data.active)
            + " confirmed=" + to_string(data.confirmed)
            + " revenue_cents=" + to_string(data.revenue)
            + " mean_total_cents=" + to_string(data.mean_total)
            + " median_total_cents=" + to_string(data.median_total)
            + " p90_eta_min=" + to_string(data.p90_eta),
        "TOP r=" + data.top_rid + " revenue_cents=" + to_string(data.top_revenue),
    };
}
