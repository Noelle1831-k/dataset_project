#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool key_less(const Scene &left, const Scene &right, const string &mode) {
    if (mode == "score") {
        return tie(left.score, left.start, left.ident) < tie(right.score, right.start, right.ident);
    }
    if (mode == "id") {
        return tie(left.ident, left.start, left.score) < tie(right.ident, right.start, right.score);
    }
    return tie(left.start, left.score, left.ident) < tie(right.start, right.score, right.ident);
}
} // namespace

bool engine::srch_matches(const Scene &scene, i64 low, i64 high, bool has_label,
                          const string &label) {
    if (scene.score < low || scene.score > high) {
        return false;
    }
    if (has_label && scene.label != label) {
        return false;
    }
    return true;
}

vector<Scene> engine::srch_filter(vector<Scene> scenes, i64 low, i64 high, bool has_label,
                                  const string &label, const string &mode,
                                  const string &order) {
    vector<Scene> selected;
    for (const Scene &scene : scenes) {
        if (srch_matches(scene, low, high, has_label, label)) {
            selected.push_back(scene);
        }
    }
    bool descending = order == "desc";
    sort(selected.begin(), selected.end(), [&](const Scene &left, const Scene &right) {
        if (descending) {
            return key_less(right, left, mode);
        }
        return key_less(left, right, mode);
    });
    return selected;
}

vector<Scene> engine::srch_leaderboard(vector<Scene> scenes, size_t limit) {
    sort(scenes.begin(), scenes.end(), [](const Scene &left, const Scene &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.start != right.start) {
            return left.start < right.start;
        }
        return left.ident < right.ident;
    });
    if (scenes.size() > limit) {
        scenes.resize(limit);
    }
    return scenes;
}
