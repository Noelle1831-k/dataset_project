#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const char *const KIND_NAMES[4] = {"room", "corridor", "trap", "treasure"};

bool parse_kind(const string &text, string &kind) {
    string lowered = text;
    transform(lowered.begin(), lowered.end(), lowered.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    for (const char *candidate : KIND_NAMES) {
        if (lowered == candidate) {
            kind = lowered;
            return true;
        }
    }
    return false;
}

Tile make_tile(const string &tile_id, const string &kind, int x, int y,
               int value, int risk) {
    Tile tile;
    tile.tile_id = tile_id;
    tile.kind = kind;
    tile.x = x;
    tile.y = y;
    tile.value = value;
    tile.risk = risk;
    return tile;
}

int tile_cost(const Tile &tile) {
    if (tile.kind == "room") {
        return 8;
    }
    if (tile.kind == "corridor") {
        return 4;
    }
    if (tile.kind == "trap") {
        return 6;
    }
    return 12;
}

i64 tile_score(const Tile &tile, int links) {
    const i64 base = static_cast<i64>(tile.value) * (100 - tile.risk) / 100;
    i64 bonus = 0;
    if (tile.kind == "room") {
        bonus = 20;
    } else if (tile.kind == "corridor") {
        bonus = 10;
    } else if (tile.kind == "treasure") {
        bonus = 30;
    }
    return base + bonus + static_cast<i64>(4 * links);
}

string tile_label(const Tile &tile, int links) {
    ostringstream text;
    text << tile.tile_id << " kind=" << tile.kind << " value=" << tile.value
         << " risk=" << tile.risk << " score=" << tile_score(tile, links)
         << " links=" << links;
    return text.str();
}

}  // namespace engine
