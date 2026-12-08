#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
pair<string, string> canonical_pair(const string &first, const string &second) {
    if (first <= second) {
        return make_pair(first, second);
    }
    return make_pair(second, first);
}
}  // namespace

namespace engine {

void Registry::reset(int width_value, int height_value, int budget_value) {
    active = true;
    width = width_value;
    height = height_value;
    budget = budget_value;
    used = 0;
    tiles.clear();
    links.clear();
}

Tile *Registry::find(const string &tile_id) {
    auto found = tiles.find(tile_id);
    return found == tiles.end() ? nullptr : &found->second;
}

const Tile *Registry::find(const string &tile_id) const {
    auto found = tiles.find(tile_id);
    return found == tiles.end() ? nullptr : &found->second;
}

int Registry::remaining() const {
    return budget - used;
}

void Registry::add(const Tile &tile) {
    tiles[tile.tile_id] = tile;
    used += tile_cost(tile);
}

bool Registry::has_link(const string &first, const string &second) const {
    return links.count(canonical_pair(first, second)) != 0;
}

void Registry::link(const string &first, const string &second) {
    links.insert(canonical_pair(first, second));
}

int Registry::degree(const string &tile_id) const {
    int total = 0;
    for (const auto &edge : links) {
        if (edge.first == tile_id || edge.second == tile_id) {
            ++total;
        }
    }
    return total;
}

RemoveResult Registry::remove(const string &tile_id) {
    RemoveResult result;
    auto found = tiles.find(tile_id);
    result.cost = tile_cost(found->second);
    tiles.erase(found);
    for (auto iterator = links.begin(); iterator != links.end();) {
        if (iterator->first == tile_id || iterator->second == tile_id) {
            iterator = links.erase(iterator);
            ++result.removed;
        } else {
            ++iterator;
        }
    }
    used -= result.cost;
    return result;
}

RegistryState Registry::snapshot() const {
    RegistryState state;
    state.width = width;
    state.height = height;
    state.budget = budget;
    state.used = used;
    state.tiles = tiles;
    state.links = links;
    return state;
}

void Registry::restore(const RegistryState &state) {
    active = true;
    width = state.width;
    height = state.height;
    budget = state.budget;
    used = state.used;
    tiles = state.tiles;
    links = state.links;
}

vector<string> Registry::all_ids() const {
    vector<string> ids;
    ids.reserve(tiles.size());
    for (const auto &entry : tiles) {
        ids.push_back(entry.first);
    }
    sort(ids.begin(), ids.end());
    return ids;
}

}  // namespace engine
