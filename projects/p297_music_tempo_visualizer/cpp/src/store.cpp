#include "app.hpp"

using namespace std;

long long last_ms(const Track &track) {
    if (track.samples.empty()) {
        return -1;
    }
    return track.samples.back().ms;
}

int index_of(const Track &track, long long ms) {
    int low = 0;
    int high = static_cast<int>(track.samples.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (track.samples[mid].ms == ms) {
            return mid;
        }
        if (track.samples[mid].ms < ms) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

void add_sample(Track &track, long long ms, int bpm) {
    Sample sample;
    sample.ms = ms;
    sample.bpm = bpm;
    track.samples.push_back(sample);
}

bool insert_sample(Track &track, long long ms, int bpm) {
    size_t pos = 0;
    while (pos < track.samples.size() && track.samples[pos].ms < ms) {
        pos += 1;
    }
    if (pos < track.samples.size() && track.samples[pos].ms == ms) {
        return false;
    }
    Sample sample;
    sample.ms = ms;
    sample.bpm = bpm;
    track.samples.insert(track.samples.begin() + static_cast<long>(pos), sample);
    return true;
}

bool set_sample(Track &track, long long ms, int bpm) {
    int pos = index_of(track, ms);
    if (pos < 0) {
        return false;
    }
    track.samples[pos].bpm = bpm;
    return true;
}

bool del_sample(Track &track, long long ms) {
    int pos = index_of(track, ms);
    if (pos < 0) {
        return false;
    }
    track.samples.erase(track.samples.begin() + pos);
    return true;
}

vector<int> bpm_values(const Track &track) {
    vector<int> values;
    for (size_t i = 0; i < track.samples.size(); i += 1) {
        values.push_back(track.samples[i].bpm);
    }
    return values;
}

bool store_exists(const Store &store, const string &tid) {
    return store.tracks.find(tid) != store.tracks.end();
}

Track *store_get(Store &store, const string &tid) {
    map<string, Track>::iterator it = store.tracks.find(tid);
    if (it == store.tracks.end()) {
        return NULL;
    }
    return &it->second;
}

bool store_create(Store &store, const string &tid, long long base) {
    if (store_exists(store, tid)) {
        return false;
    }
    Track track;
    track.tid = tid;
    track.base = base;
    store.tracks[tid] = track;
    return true;
}

bool store_drop(Store &store, const string &tid) {
    map<string, Track>::iterator it = store.tracks.find(tid);
    if (it == store.tracks.end()) {
        return false;
    }
    store.tracks.erase(it);
    return true;
}

void store_restore(Store &store, const Track &track) {
    store.tracks[track.tid] = track;
}

vector<string> store_ids(const Store &store) {
    vector<string> ids;
    map<string, Track>::const_iterator it = store.tracks.begin();
    while (it != store.tracks.end()) {
        ids.push_back(it->first);
        ++it;
    }
    return ids;
}
