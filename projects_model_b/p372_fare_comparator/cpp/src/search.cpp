#include "common.hpp"
using namespace std;
namespace engine {

vector<const Quote *> filterQuotes(const vector<Quote> &quotes,
                                   const string &mode, i64 maximum) {
    vector<const Quote *> rows;
    for (const Quote &quote : quotes) {
        if (quote.mode == mode && quote.fare <= maximum) rows.push_back(&quote);
    }
    sort(rows.begin(), rows.end(), [](const Quote *left, const Quote *right) {
        if (left->fare != right->fare) return left->fare < right->fare;
        if (left->provider != right->provider) return left->provider < right->provider;
        return left->route < right->route;
    });
    return rows;
}

vector<Row> leaderboard(const vector<Quote> &quotes, size_t limit) {
    map<string, i64> wins;
    for (const Quote &quote : quotes) {
        if (quote.best) wins[quote.provider] += 1;
    }
    vector<Row> rows;
    for (const auto &entry : wins) rows.push_back(Row{entry.first, entry.second});
    sort(rows.begin(), rows.end(), [](const Row &left, const Row &right) {
        if (left.wins != right.wins) return left.wins > right.wins;
        return left.ident < right.ident;
    });
    if (rows.size() > limit) rows.resize(limit);
    return rows;
}

Stats statistics(const vector<Quote> &quotes) {
    vector<i64> values;
    for (const Quote &quote : quotes) values.push_back(quote.fare);
    sort(values.begin(), values.end());
    Stats stats;
    stats.count = static_cast<i64>(values.size());
    if (values.empty()) return stats;
    i64 total = 0;
    for (i64 value : values) total += value;
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        stats.median = values[middle];
    } else {
        stats.median = (values[middle - 1] + values[middle]) / 2;
    }
    stats.min = values.front();
    stats.max = values.back();
    stats.mean = total / stats.count;
    stats.p90 = values[((values.size() - 1) * 90) / 100];
    map<string, bool> routes;
    for (const Quote &quote : quotes) routes[quote.route] = true;
    stats.routes = static_cast<i64>(routes.size());
    return stats;
}
}  // namespace engine
