#include "common.hpp"

using namespace std;

namespace engine {
namespace srch {

string assetLine(const Asset &asset) {
    i64 util = dom::utilization(asset);
    return "ASSET id=" + asset.ident + " kind=" + dom::kindName(asset.kind) +
        " zone=" + dom::zoneName(asset.zone) + " flow=" + to_string(asset.flow) +
        " capacity=" + to_string(asset.capacity) + " util=" + to_string(util);
}

struct Row {
    Asset asset;
    i64 util;
};

vector<string> filter(const reg::Registry &registry, const Command &command) {
    lex::rejectExtra(command, {"kind", "zone", "level", "min_util", "max_util",
                               "sort", "order", "k"});
    bool hasKind = lex::hasField(command, "kind");
    bool hasZone = lex::hasField(command, "zone");
    bool hasLevel = lex::hasField(command, "level");
    Kind kind = hasKind ? dom::kindOf(command.fields.at("kind")) : Kind::Road;
    Zone zone = hasZone ? dom::zoneOf(command.fields.at("zone")) : Zone::North;
    Level level = hasLevel ? dom::levelOf(-1) : Level::Low;
    if (hasLevel) {
        const string &text = command.fields.at("level");
        if (text == "LOW") level = Level::Low;
        else if (text == "MEDIUM") level = Level::Medium;
        else if (text == "HIGH") level = Level::High;
        else if (text == "CRITICAL") level = Level::Critical;
        else throw EngineError("ARG");
    }
    bool hasMin = lex::hasField(command, "min_util");
    bool hasMax = lex::hasField(command, "max_util");
    i64 minimum = hasMin ? lex::uintValue(command.fields.at("min_util")) : 0;
    i64 maximum = hasMax ? lex::uintValue(command.fields.at("max_util")) : 0;
    if (hasMin && hasMax && minimum > maximum) throw EngineError("ARG");
    string sortKey = lex::hasField(command, "sort") ? command.fields.at("sort") : "id";
    string order = lex::hasField(command, "order") ? command.fields.at("order") : "asc";
    if ((sortKey != "id" && sortKey != "util") ||
        (order != "asc" && order != "desc")) throw EngineError("ARG");
    bool hasLimit = lex::hasField(command, "k");
    i64 limit = hasLimit ? lex::uintValue(command.fields.at("k"), 1000) : 0;

    vector<Row> matched;
    for (const Asset &asset : registry.sortedAssets()) {
        i64 util = dom::utilization(asset);
        if (hasKind && asset.kind != kind) continue;
        if (hasZone && asset.zone != zone) continue;
        if (hasLevel && dom::levelOf(util) != level) continue;
        if (hasMin && util < minimum) continue;
        if (hasMax && util > maximum) continue;
        matched.push_back(Row{asset, util});
    }
    if (sortKey == "id") {
        sort(matched.begin(), matched.end(), [](const Row &left, const Row &right) {
            return left.asset.ident < right.asset.ident;
        });
        if (order == "desc") reverse(matched.begin(), matched.end());
    } else {
        sort(matched.begin(), matched.end(), [&order](const Row &left, const Row &right) {
            if (left.util != right.util) {
                return order == "desc" ? left.util > right.util : left.util < right.util;
            }
            return left.asset.ident < right.asset.ident;
        });
    }
    i64 shown = static_cast<i64>(matched.size());
    if (hasLimit && limit < shown) shown = limit;
    vector<string> lines{"FILTER matched=" + to_string(matched.size()) +
                         " shown=" + to_string(shown)};
    for (i64 index = 0; index < shown; ++index) {
        lines.push_back(assetLine(matched[static_cast<size_t>(index)].asset));
    }
    return lines;
}

}  // namespace srch
}  // namespace engine
