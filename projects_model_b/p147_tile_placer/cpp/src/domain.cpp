#include "common.hpp"

using namespace std;
using namespace engine;

const array<string, 5> engine::TILE_ORDER = {"RUBY", "TOPAZ", "EMERALD", "AMBER", "ONYX"};

string engine::normalize_tile(const string &raw) {
    string name = raw;
    for (char &ch : name) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (tile_index(name) < 0) {
        throw CliError("TILE");
    }
    return name;
}

int engine::tile_index(const string &tile) {
    for (size_t index = 0; index < TILE_ORDER.size(); ++index) {
        if (TILE_ORDER[index] == tile) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

i64 engine::base_points(const string &tile) {
    static const array<i64, 5> values = {9, 7, 5, 3, 1};
    const int index = tile_index(tile);
    return index < 0 ? 0 : values[static_cast<size_t>(index)];
}

string engine::tile_text(const map<string, int> &tiles) {
    string text;
    for (const string &tile : TILE_ORDER) {
        const auto found = tiles.find(tile);
        if (found == tiles.end() || found->second <= 0) {
            continue;
        }
        if (!text.empty()) {
            text += ",";
        }
        text += tile + ":" + to_string(found->second);
    }
    return text.empty() ? "NONE" : text;
}

i64 engine::adjacency_points(const string &tile, const vector<Placement> &adjacent) {
    i64 same = 0;
    for (const Placement &item : adjacent) {
        if (item.tile == tile) {
            ++same;
        }
    }
    return same * 3 + static_cast<i64>(adjacent.size()) - same;
}

i64 engine::pattern_points(int horizontal, int vertical) {
    i64 bonus = horizontal >= 3 ? 8 : 0;
    bonus += vertical >= 3 ? 8 : 0;
    return bonus;
}

i64 engine::placement_points(const string &tile, const vector<Placement> &adjacent,
                             int horizontal, int vertical) {
    return base_points(tile) + adjacency_points(tile, adjacent) +
           pattern_points(horizontal, vertical);
}
