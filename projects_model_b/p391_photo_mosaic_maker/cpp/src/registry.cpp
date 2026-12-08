#include "common.hpp"

using namespace std;

namespace engine {

Tile& Registry::putTile(const string& tid, int r, int g, int b, i64 stock) {
    auto it = tiles_.find(tid);
    if (it == tiles_.end()) {
        Tile fresh;
        fresh.tid = tid;
        fresh.r = r;
        fresh.g = g;
        fresh.b = b;
        fresh.stock = stock;
        return tiles_.emplace(tid, fresh).first->second;
    }
    Tile& existing = it->second;
    existing.r = r;
    existing.g = g;
    existing.b = b;
    existing.stock = stock;
    return existing;
}

Tile* Registry::tile(const string& tid) {
    auto it = tiles_.find(tid);
    return it == tiles_.end() ? nullptr : &it->second;
}

const Tile* Registry::tile(const string& tid) const {
    auto it = tiles_.find(tid);
    return it == tiles_.end() ? nullptr : &it->second;
}

Mosaic* Registry::mosaic(const string& mid) {
    auto it = mosaics_.find(mid);
    return it == mosaics_.end() ? nullptr : &it->second;
}

const Mosaic* Registry::mosaic(const string& mid) const {
    auto it = mosaics_.find(mid);
    return it == mosaics_.end() ? nullptr : &it->second;
}

Mosaic& Registry::addMosaic(const string& mid, int cols, int rows, int mode) {
    Mosaic fresh;
    fresh.mid = mid;
    fresh.cols = cols;
    fresh.rows = rows;
    fresh.mode = mode;
    fresh.cells.assign(static_cast<size_t>(cols * rows), "");
    mosaics_[mid] = fresh;
    return mosaics_[mid];
}

vector<string> Registry::tileIds() const {
    vector<string> ids;
    ids.reserve(tiles_.size());
    for (const auto& entry : tiles_) {
        ids.push_back(entry.first);
    }
    sort(ids.begin(), ids.end());
    return ids;
}

i64 Registry::totalTiles() const {
    return static_cast<i64>(tiles_.size());
}

i64 Registry::totalStock() const {
    i64 total = 0;
    for (const auto& entry : tiles_) {
        total += entry.second.stock;
    }
    return total;
}

int Registry::filledCount(const Mosaic& target) const {
    int filled = 0;
    for (size_t i = 0; i < target.cells.size(); i += 1) {
        if (!target.cells[i].empty()) {
            filled += 1;
        }
    }
    return filled;
}

}  // namespace engine
