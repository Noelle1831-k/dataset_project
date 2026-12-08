#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void OperationEngine::ensure_active() const {
    if (!registry.active) {
        throw EngineError("ERR STATE");
    }
}

vector<string> OperationEngine::init(const FieldMap &fields) {
    const int width = decode_uint(fields.at("width"), "width", 1, 50);
    const int height = decode_uint(fields.at("height"), "height", 1, 50);
    const int budget = decode_uint(fields.at("budget"), "budget", 1, 9999);
    registry.reset(width, height, budget);
    journal.clear();
    return {"OK INIT width=" + to_string(width) + " height=" + to_string(height) +
            " budget=" + to_string(budget)};
}

vector<string> OperationEngine::place(const FieldMap &fields) {
    ensure_active();
    const string tile_id = require_id(fields, "id");
    string kind;
    if (!parse_kind(fields.at("kind"), kind)) {
        throw EngineError("ERR KIND K=" + fields.at("kind"));
    }
    const int x = decode_uint(fields.at("x"), "x");
    const int y = decode_uint(fields.at("y"), "y");
    const int value = decode_uint(fields.at("value"), "value", 0, 1000);
    const int risk = decode_uint(fields.at("risk"), "risk", 0, 100);
    if (x >= registry.width || y >= registry.height) {
        throw EngineError("ERR BOUNDS id=" + tile_id);
    }
    if (registry.find(tile_id) != nullptr) {
        throw EngineError("ERR DUP id=" + tile_id);
    }
    for (const auto &entry : registry.tiles) {
        if (entry.second.x == x && entry.second.y == y) {
            throw EngineError("ERR OCCUPIED x=" + to_string(x) +
                              " y=" + to_string(y));
        }
    }
    const Tile tile = make_tile(tile_id, kind, x, y, value, risk);
    const int cost = tile_cost(tile);
    if (cost > registry.remaining()) {
        throw EngineError("ERR BUDGET needed=" + to_string(cost) +
                          " remaining=" + to_string(registry.remaining()));
    }
    journal.push(registry);
    registry.add(tile);
    return {"OK PLACE id=" + tile_id + " cost=" + to_string(cost) +
            " score=" + to_string(tile_score(tile, 0))};
}

vector<string> OperationEngine::link(const FieldMap &fields) {
    ensure_active();
    const string first = require_id(fields, "from");
    const string second = require_id(fields, "to");
    if (first == second) {
        throw EngineError("ERR ARG field=to");
    }
    for (const string &tile_id : {first, second}) {
        if (registry.find(tile_id) == nullptr) {
            throw EngineError("ERR NOT_FOUND id=" + tile_id);
        }
    }
    const Tile *one = registry.find(first);
    const Tile *two = registry.find(second);
    const int distance = abs(one->x - two->x) + abs(one->y - two->y);
    if (distance > 3) {
        throw EngineError("ERR RANGE distance=" + to_string(distance));
    }
    if (registry.has_link(first, second)) {
        throw EngineError("ERR LINKED from=" + first + " to=" + second);
    }
    journal.push(registry);
    registry.link(first, second);
    return {"OK LINK from=" + first + " to=" + second +
            " links=" + to_string(registry.links.size())};
}

vector<string> OperationEngine::remove(const FieldMap &fields) {
    ensure_active();
    const string tile_id = require_id(fields, "id");
    if (registry.find(tile_id) == nullptr) {
        throw EngineError("ERR NOT_FOUND id=" + tile_id);
    }
    journal.push(registry);
    const RemoveResult result = registry.remove(tile_id);
    return {"OK REMOVE id=" + tile_id + " freed=" + to_string(result.cost) +
            " links_removed=" + to_string(result.removed)};
}

vector<string> OperationEngine::rollback(const FieldMap &fields) {
    ensure_active();
    const string raw = fields.count("steps") == 0 ? "1" : fields.at("steps");
    const int steps = decode_uint(raw, "steps", 1, 20);
    if (journal.size() == 0) {
        throw EngineError("ERR EMPTY");
    }
    const int actual = journal.rollback(registry, steps);
    return {"OK ROLLBACK steps=" + to_string(actual) +
            " cells=" + to_string(registry.tiles.size())};
}

}  // namespace engine
