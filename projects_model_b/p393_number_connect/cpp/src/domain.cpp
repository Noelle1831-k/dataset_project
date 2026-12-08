#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

i64 score_of(i64 length, i64 gap) {
    i64 steps = length - 1;
    if (steps <= 0) {
        return 0;
    }
    i64 raw = 1000 * steps + 40 * steps * steps - gap;
    if (raw < 0) {
        return 0;
    }
    return raw;
}

bool chain_ok(i64 prev_num, i64 next_num) {
    return next_num == prev_num + 1;
}

void extend_path(Path& path, const Tile& tile) {
    const Tile& prev = path.last();
    path.gap += llabs(tile.x - prev.x) + llabs(tile.y - prev.y);
    path.tiles.push_back(tile);
    path.score = score_of(path.length(), path.gap);
}

bool compare_paths(const Path& left, const Path& right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.head != right.head) {
        return left.head < right.head;
    }
    return left.length() > right.length();
}

}  // namespace engine
