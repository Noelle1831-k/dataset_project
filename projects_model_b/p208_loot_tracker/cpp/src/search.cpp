#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> kFilterKeys = {"cat", "min_qty", "max_value", "status"};

FilterSpec engine::parseFilter(const Pairs &pairs) {
    pairs.rejectOthers(kFilterKeys);
    FilterSpec spec;
    if (pairs.has("cat")) {
        spec.hasCategory = true;
        spec.category = decodeEnum(pairs.value("cat"), categories());
    }
    if (pairs.has("min_qty")) {
        spec.hasMinQty = true;
        spec.minQty = decodeInt(pairs.value("min_qty"), 0, kQtyMax);
    }
    if (pairs.has("max_value")) {
        spec.hasMaxValue = true;
        spec.maxValue = decodeInt(pairs.value("max_value"), 0, kValueMax);
    }
    if (pairs.has("status")) {
        spec.hasStatus = true;
        spec.status = decodeEnum(pairs.value("status"), statuses());
    }
    return spec;
}

bool engine::matchesFilter(const Item &item, const FilterSpec &spec, i64 clock) {
    if (spec.hasCategory && item.category != spec.category) return false;
    if (spec.hasMinQty && item.qty < spec.minQty) return false;
    if (spec.hasMaxValue && item.value > spec.maxValue) return false;
    if (spec.hasStatus && statusOf(item, clock) != spec.status) return false;
    return true;
}

vector<Item> engine::selectItems(const Registry &registry, const FilterSpec &spec, i64 clock) {
    vector<Item> chosen;
    for (const Item &item : registry.ordered()) {
        if (matchesFilter(item, spec, clock)) chosen.push_back(item);
    }
    return chosen;
}

vector<string> engine::renderFilter(const vector<Item> &chosen, i64 clock) {
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(chosen.size()));
    for (const Item &item : chosen) {
        lines.push_back("ITEM " + describeItem(item, clock));
    }
    return lines;
}

static i64 scoreOf(const Item &item, const string &sortKey) {
    if (sortKey == "qty") return item.qty;
    if (sortKey == "total") return itemTotal(item);
    return item.value;
}

pair<i64, string> engine::parseLeaderboard(const Pairs &pairs) {
    pairs.require({"k"});
    pairs.rejectOthers({"k", "by"});
    i64 rank = decodeInt(pairs.value("k"), 1, 64);
    string sortKey = "value";
    if (pairs.has("by")) {
        sortKey = decodeEnum(pairs.value("by"), sortKeys());
    }
    return make_pair(rank, sortKey);
}

vector<string> engine::buildLeaderboard(const Registry &registry, i64 rank, const string &sortKey) {
    vector<Item> entries = registry.ordered();
    if (entries.empty()) throw ProtocolError{Code::Empty};
    vector<pair<i64, string>> scored;
    scored.reserve(entries.size());
    for (const Item &item : entries) {
        scored.push_back(make_pair(scoreOf(item, sortKey), item.id));
    }
    sort(scored.begin(), scored.end(),
         [](const pair<i64, string> &left, const pair<i64, string> &right) {
             if (left.first != right.first) return left.first > right.first;
             return left.second < right.second;
         });
    i64 shown = rank < static_cast<i64>(scored.size()) ? rank : static_cast<i64>(scored.size());
    vector<string> lines;
    lines.push_back("OK LEADERBOARD k=" + to_string(rank) + " shown=" + to_string(shown));
    for (i64 index = 0; index < shown; ++index) {
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" +
                        scored[static_cast<size_t>(index)].second + " score=" +
                        to_string(scored[static_cast<size_t>(index)].first));
    }
    return lines;
}
