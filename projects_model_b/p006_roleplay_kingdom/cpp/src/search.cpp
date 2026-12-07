#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> RANGE_KEYS = {"min_gold", "max_gold", "min_food", "max_food",
    "min_troops", "max_troops", "min_power", "max_power"};
const vector<string> SORT_KEYS = {"id", "name", "gold", "food", "troops", "power", "stability"};
const vector<string> METRICS = {"gold", "food", "troops", "power", "stability"};

i64 valueOf(const Kingdom& k, const string& key) {
    return key == "gold" ? k.gold : key == "food" ? k.food :
           key == "troops" ? k.troops : key == "power" ? domPower(k) : k.stability;
}

Status parseLimit(const Command& command, i64& limit) {
    auto found = command.params.find("limit");
    Status status = lexParseUint(found == command.params.end() ? "10" : found->second, limit);
    if (status != Status::Ok) return status;
    return (limit < 1 || limit > 50) ? Status::BadArg : Status::Ok;
}
} // namespace

string engine::srchFormatRow(const Kingdom& kingdom) {
    return "ROW id=" + kingdom.kid + " name=" + kingdom.name +
           " gold=" + to_string(kingdom.gold) + " food=" + to_string(kingdom.food) +
           " troops=" + to_string(kingdom.troops) + " pop=" + to_string(kingdom.pop) +
           " stability=" + to_string(kingdom.stability) +
           " power=" + to_string(domPower(kingdom));
}

Result engine::srchFilter(const Registry& registry, const Command& command) {
    Status status = lexCheckKeys(command, {"mode"}, 
        {"min_gold", "max_gold", "min_food", "max_food", "min_troops", "max_troops",
         "min_power", "max_power", "sort", "order", "limit"});
    if (status != Status::Ok) return errResult(status);
    string sortKey = command.params.count("sort") ? command.params.at("sort") : "id";
    string order = command.params.count("order") ? command.params.at("order") : "asc";
    if (find(SORT_KEYS.begin(), SORT_KEYS.end(), sortKey) == SORT_KEYS.end() ||
        (order != "asc" && order != "desc")) return errResult(Status::BadArg);
    i64 limit = 0;
    status = parseLimit(command, limit);
    if (status != Status::Ok) return errResult(status);
    map<string, i64> bounds;
    for (const string& key : RANGE_KEYS) {
        auto found = command.params.find(key);
        if (found != command.params.end()) {
            i64 value = 0;
            status = lexParseUint(found->second, value);
            if (status != Status::Ok) return errResult(status);
            bounds[key] = value;
        }
    }
    for (const auto& pair : {make_pair("min_gold", "max_gold"), make_pair("min_food", "max_food"),
                             make_pair("min_troops", "max_troops"), make_pair("min_power", "max_power")}) {
        auto low = bounds.find(pair.first);
        auto high = bounds.find(pair.second);
        if (low != bounds.end() && high != bounds.end() && low->second > high->second) {
            return errResult(Status::BadArg);
        }
    }
    vector<const Kingdom*> rows;
    for (const Kingdom& k : registry.items) {
        bool match = true;
        for (const auto& item : {make_pair(std::string("min_gold"), k.gold), make_pair(std::string("max_gold"), k.gold),
                                 make_pair(std::string("min_food"), k.food), make_pair(std::string("max_food"), k.food),
                                 make_pair(std::string("min_troops"), k.troops), make_pair(std::string("max_troops"), k.troops),
                                 make_pair(std::string("min_power"), domPower(k)), make_pair(std::string("max_power"), domPower(k))}) {
            auto bound = bounds.find(item.first);
            if (bound == bounds.end()) continue;
            if (item.first.rfind("min_", 0) == 0 && item.second < bound->second) match = false;
            if (item.first.rfind("max_", 0) == 0 && item.second > bound->second) match = false;
        }
        if (match) rows.push_back(&k);
    }
    stable_sort(rows.begin(), rows.end(), [&](const Kingdom* a, const Kingdom* b) {
        int cmp = 0;
        if (sortKey == "id" || sortKey == "name") {
            const string& left = sortKey == "id" ? a->kid : a->name;
            const string& right = sortKey == "id" ? b->kid : b->name;
            cmp = left < right ? -1 : left > right ? 1 : 0;
        } else {
            i64 left = valueOf(*a, sortKey);
            i64 right = valueOf(*b, sortKey);
            cmp = left < right ? -1 : left > right ? 1 : 0;
        }
        if (cmp != 0) return order == "desc" ? cmp > 0 : cmp < 0;
        return a->kid < b->kid;
    });
    vector<string> lines = {"FILTER count=" + to_string(rows.size())};
    for (size_t i = 0; i < rows.size() && static_cast<i64>(i) < limit; ++i) {
        lines.push_back(srchFormatRow(*rows[i]));
    }
    return okResult(std::move(lines));
}

Result engine::srchLeaderboard(const Registry& registry, const Command& command) {
    Status status = lexCheckKeys(command, {"mode", "metric"}, {"limit"});
    if (status != Status::Ok) return errResult(status);
    const string& metric = command.params.at("metric");
    if (find(METRICS.begin(), METRICS.end(), metric) == METRICS.end()) {
        return errResult(Status::BadArg);
    }
    i64 limit = 0;
    status = parseLimit(command, limit);
    if (status != Status::Ok) return errResult(status);
    vector<const Kingdom*> rows;
    for (const Kingdom& k : registry.items) rows.push_back(&k);
    stable_sort(rows.begin(), rows.end(), [&](const Kingdom* a, const Kingdom* b) {
        int cmp = 0;
        if (metric == "id" || metric == "name") {
            const string& left = metric == "id" ? a->kid : a->name;
            const string& right = metric == "id" ? b->kid : b->name;
            cmp = left < right ? -1 : left > right ? 1 : 0;
        } else {
            i64 left = valueOf(*a, metric);
            i64 right = valueOf(*b, metric);
            cmp = left < right ? -1 : left > right ? 1 : 0;
        }
        if (cmp != 0) return cmp > 0;
        return a->kid < b->kid;
    });
    vector<string> lines = {"LEADERBOARD metric=" + metric + " count=" + to_string(rows.size())};
    for (size_t i = 0; i < rows.size() && static_cast<i64>(i) < limit; ++i) {
        lines.push_back(srchFormatRow(*rows[i]));
    }
    return okResult(std::move(lines));
}

Result engine::srchReport(const Registry& registry, const Command& command) {
    Status status = lexCheckKeys(command, {"mode", "id"});
    if (status != Status::Ok) return errResult(status);
    const string& kid = command.params.at("id");
    const Kingdom* k = regGet(registry, kid);
    if (k == nullptr) return errResult(Status::NotFound);
    auto counts = regRelationCounts(registry, kid);
    string line = "REPORT id=" + k->kid + " name=" + k->name +
        " gold=" + to_string(k->gold) + " food=" + to_string(k->food) +
        " troops=" + to_string(k->troops) + " pop=" + to_string(k->pop) +
        " stability=" + to_string(k->stability) + " power=" + to_string(domPower(*k)) +
        " farm=" + to_string(k->farm) + " barracks=" + to_string(k->barracks) +
        " market=" + to_string(k->market) + " wall=" + to_string(k->wall) +
        " allies=" + to_string(counts.first) + " wars=" + to_string(counts.second);
    return okResult({line});
}
