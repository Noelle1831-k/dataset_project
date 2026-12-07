/* Core entity containers, lookup helpers and full-state clone/restore. */

#include "app.hpp"

long long seg_count(const Video &video) {
    return static_cast<long long>(video.segs.size());
}

vector<Segment> sorted_segs(const Video &video) {
    vector<Segment> copy = video.segs;
    sort(copy.begin(), copy.end(), [](const Segment &a, const Segment &b) {
        if (a.start != b.start) {
            return a.start < b.start;
        }
        return a.end < b.end;
    });
    return copy;
}

Store new_store() {
    Store store;
    return store;
}

long long store_count(const Store &store) {
    return static_cast<long long>(store.videos.size());
}

bool store_at_capacity(const Store &store) {
    return store.videos.size() >= static_cast<size_t>(MAX_VIDEOS);
}

bool store_has(const Store &store, const string &vid) {
    return store.videos.find(vid) != store.videos.end();
}

Video *store_get(Store &store, const string &vid) {
    auto found = store.videos.find(vid);
    if (found == store.videos.end()) {
        return nullptr;
    }
    return &found->second;
}

const Video *store_get(const Store &store, const string &vid) {
    auto found = store.videos.find(vid);
    if (found == store.videos.end()) {
        return nullptr;
    }
    return &found->second;
}

void store_put(Store &store, const Video &video) {
    store.videos[video.vid] = video;
}

bool store_drop(Store &store, const string &vid) {
    return store.videos.erase(vid) > 0;
}

vector<string> store_ids(const Store &store) {
    vector<string> ids;
    for (const auto &entry : store.videos) {
        ids.push_back(entry.first);
    }
    return ids;
}

vector<Video> all_videos(const Store &store) {
    vector<Video> videos;
    for (const auto &entry : store.videos) {
        videos.push_back(entry.second);
    }
    return videos;
}

Video clone_video(const Video &video) {
    Video copy;
    copy.vid = video.vid;
    copy.dur = video.dur;
    copy.lang = video.lang;
    copy.base = video.base;
    copy.segs = video.segs;
    copy.generated = video.generated;
    copy.score = video.score;
    copy.lines = video.lines;
    copy.cues = video.cues;
    return copy;
}

Store clone_store(const Store &store) {
    Store snapshot;
    for (const auto &entry : store.videos) {
        snapshot.videos[entry.first] = clone_video(entry.second);
    }
    return snapshot;
}

long long restore_store(Store &store, const Store &snapshot) {
    store.videos.clear();
    for (const auto &entry : snapshot.videos) {
        store.videos[entry.first] = clone_video(entry.second);
    }
    return store_count(store);
}
