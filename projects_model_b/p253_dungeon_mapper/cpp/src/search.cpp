#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool valid_kind_name(const string &kind) {
    return kind == "room" || kind == "corridor" || kind == "trap" ||
           kind == "treasure";
}
}  // namespace

namespace engine {

vector<string> query_tiles(const Registry &registry, const FieldMap &fields) {
    string kind = "all";
    auto kind_entry = fields.find("kind");
    if (kind_entry != fields.end()) {
        kind = kind_entry->second;
        transform(kind.begin(), kind.end(), kind.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    }
    if (kind != "all" && !valid_kind_name(kind)) {
        throw EngineError("ERR KIND K=" + kind);
    }
    const int minimum = decode_uint(
        fields.count("min_value") == 0 ? "0" : fields.at("min_value"),
        "min_value", 0, 1000);
    const int maximum = decode_uint(
        fields.count("max_risk") == 0 ? "100" : fields.at("max_risk"),
        "max_risk", 0, 100);
    string order = "score";
    auto order_entry = fields.find("sort");
    if (order_entry != fields.end()) {
        order = order_entry->second;
        transform(order.begin(), order.end(), order.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    }
    if (order != "score" && order != "value" && order != "risk" &&
        order != "id") {
        throw EngineError("ERR ARG field=sort");
    }
    const int limit = decode_uint(
        fields.count("top") == 0 ? "10" : fields.at("top"),
        "top", 1, 50);

    vector<const Tile *> selected;
    for (const string &tile_id : registry.all_ids()) {
        const Tile *tile = registry.find(tile_id);
        if (kind != "all" && tile->kind != kind) {
            continue;
        }
        if (tile->value < minimum || tile->risk > maximum) {
            continue;
        }
        selected.push_back(tile);
    }

    if (order == "id") {
        sort(selected.begin(), selected.end(),
             [](const Tile *one, const Tile *two) {
                 return one->tile_id < two->tile_id;
             });
    } else {
        sort(selected.begin(), selected.end(),
             [&registry, &order](const Tile *one, const Tile *two) {
                 i64 left = 0;
                 i64 right = 0;
                 if (order == "value") {
                     left = one->value;
                     right = two->value;
                 } else if (order == "risk") {
                     left = one->risk;
                     right = two->risk;
                 } else {
                     left = tile_score(*one, registry.degree(one->tile_id));
                     right = tile_score(*two, registry.degree(two->tile_id));
                 }
                 if (left != right) {
                     return left > right;
                 }
                 return one->tile_id < two->tile_id;
             });
    }

    const size_t shown = min(static_cast<size_t>(limit), selected.size());
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(selected.size()) +
                    " shown=" + to_string(shown));
    for (size_t index = 0; index < shown; ++index) {
        const Tile *tile = selected[index];
        lines.push_back(tile_label(*tile, registry.degree(tile->tile_id)));
    }
    return lines;
}

}  // namespace engine
