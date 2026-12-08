#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

vector<const Path*> select_window(const vector<Path>& paths, i64 lo, i64 hi, i64 min_len) {
    vector<const Path*> hits;
    for (const Path& path : paths) {
        if (path.tiles.empty()) {
            continue;
        }
        i64 number = path.tiles.front().num;
        if (number < lo || number > hi) {
            continue;
        }
        if (path.length() < min_len) {
            continue;
        }
        hits.push_back(&path);
    }
    sort(hits.begin(), hits.end(), [](const Path* left, const Path* right) {
        return compare_paths(*left, *right);
    });
    return hits;
}

vector<const Path*> top_ranked(const vector<Path>& paths, i64 k) {
    vector<const Path*> ordered;
    ordered.reserve(paths.size());
    for (const Path& path : paths) {
        ordered.push_back(&path);
    }
    sort(ordered.begin(), ordered.end(), [](const Path* left, const Path* right) {
        return compare_paths(*left, *right);
    });
    if (k < static_cast<i64>(ordered.size())) {
        ordered.resize(static_cast<size_t>(k));
    }
    return ordered;
}

}  // namespace engine
