#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::metrics {
struct Stats {
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

static Stats summarise(const vector<i64> &values) {
    Stats stats;
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    stats.mean = total / static_cast<i64>(ordered.size());
    stats.median = ordered[(ordered.size() - 1) / 2];
    size_t index = static_cast<size_t>(9 * ordered.size() / 10);
    if (index >= ordered.size()) {
        index = ordered.size() - 1;
    }
    stats.p90 = ordered[index];
    for (i64 value : ordered) {
        if (value > stats.mean * 2) {
            ++stats.outliers;
        }
    }
    return stats;
}

string report(const Registry &registry, const map<string, string> &args) {
    const vector<string> fields = {"top"};
    if (!lexer::accepts(args, fields, {})) {
        return "ERR BAD_ARGS";
    }
    i64 top = 3;
    if (args.count("top") != 0 && !lexer::parse_int(args.at("top"), top)) {
        return "ERR BAD_ARGS";
    }
    if (top < 1 || top > 8) {
        return "ERR BAD_ARGS";
    }
    if (registry.realms.empty()) {
        return "ERR EMPTY";
    }
    vector<pair<const Realm *, i64>> scored;
    vector<i64> values;
    for (const Realm &realm : registry.realms) {
        i64 score = domain::realm_score(realm, registry.living_troops(realm.name));
        scored.push_back({&realm, score});
        values.push_back(score);
    }
    Stats stats = summarise(values);
    sort(scored.begin(), scored.end(), [](const auto &left, const auto &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        if (left.first->gold != right.first->gold) {
            return left.first->gold > right.first->gold;
        }
        return left.first->name < right.first->name;
    });
    string rows;
    size_t shown = min<size_t>(scored.size(), static_cast<size_t>(top));
    for (size_t index = 0; index < shown; ++index) {
        const Realm *realm = scored[index].first;
        if (!rows.empty()) {
            rows += ";";
        }
        rows += realm->name + ":" + to_string(scored[index].second) + ":" +
                to_string(realm->gold) + ":" + to_string(realm->food) + ":" +
                realm->status;
    }
    return "OK REPORT realms=" + to_string(registry.realms.size()) +
           " armies=" + to_string(registry.armies.size()) +
           " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
           " p90=" + to_string(stats.p90) + " outliers=" + to_string(stats.outliers) +
           " rows=" + rows;
}
}
