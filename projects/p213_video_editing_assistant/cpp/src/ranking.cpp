#include "app.hpp"

#include <algorithm>

int score_of(const Item &item) {
    int base = item.quality * 100;
    int flow_distance = std::abs(item.transition_ms - 500);
    int flow = 1000 - std::min(1000, flow_distance);
    int target_cuts = item.duration_ms / 1000;
    int rhythm_distance = std::abs(item.cuts - target_cuts) * 20;
    int rhythm = 1000 - std::min(1000, rhythm_distance);
    int boost = item.boost * 10;
    int total = base + flow + rhythm + boost;
    return clamp_int(total, 0, 10000);
}

std::vector<Item> ranked_clips(const Store &store, int wanted) {
    std::vector<Item> clips;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        clips.push_back(it->second);
    }
    if (wanted < 1 || clips.empty()) {
        return std::vector<Item>();
    }
    std::sort(clips.begin(), clips.end(), [](const Item &left, const Item &right) {
        int left_score = score_of(left);
        int right_score = score_of(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.id < right.id;
    });
    int limit = std::min(wanted, static_cast<int>(clips.size()));
    return std::vector<Item>(clips.begin(), clips.begin() + limit);
}
