#include "app.hpp"
#include <algorithm>

Clip *find_clip(Store &store, const std::string &clip_id) {
    for (std::size_t index = 0; index < store.clips.size(); index += 1) {
        if (store.clips[index].id == clip_id) {
            return &store.clips[index];
        }
    }
    return nullptr;
}

bool has_clip(Store &store, const std::string &clip_id) {
    return find_clip(store, clip_id) != nullptr;
}

void put_clip(Store &store, const Clip &clip) {
    Clip *existing = find_clip(store, clip.id);
    if (existing != nullptr) {
        *existing = clip;
        return;
    }
    store.clips.push_back(clip);
}

bool remove_clip(Store &store, const std::string &clip_id) {
    for (std::size_t index = 0; index < store.clips.size(); index += 1) {
        if (store.clips[index].id == clip_id) {
            store.clips.erase(store.clips.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

std::vector<Clip> clips_in_id_order(Store &store) {
    std::vector<Clip> ordered = store.clips;
    std::sort(ordered.begin(), ordered.end(),
        [](const Clip &left, const Clip &right) {
            return left.id < right.id;
        });
    return ordered;
}

std::vector<long long> live_durations(Store &store) {
    std::vector<long long> values;
    for (std::size_t index = 0; index < store.clips.size(); index += 1) {
        values.push_back(store.clips[index].end - store.clips[index].start);
    }
    return values;
}
