#include "app.hpp"

#include <algorithm>

using namespace std;

string add_clip(Store &store, const string &cid, long long start,
                long long duration, char kind, long long gain) {
    if (store.find(cid) != nullptr) {
        return "DUP";
    }
    Clip clip;
    clip.cid = cid;
    clip.start = start;
    clip.duration = duration;
    clip.kind = kind;
    clip.gain = gain;
    clip.filter = "none";
    clip.intensity = 0;
    clip.overlays = 0;
    if (!store.insert(clip)) {
        return "LIMIT";
    }
    return "";
}

string trim_clip(Store &store, const string &cid, long long duration) {
    Clip *clip = store.find(cid);
    if (clip == nullptr) {
        return "ID";
    }
    clip->duration = duration;
    return "";
}

string merge_clips(Store &store, const string &first_id,
                   const string &second_id, const string &new_id) {
    Clip *first = store.find(first_id);
    Clip *second = store.find(second_id);
    if (first == nullptr || second == nullptr) {
        return "ID";
    }
    if (store.find(new_id) != nullptr) {
        return "DUP";
    }
    if (first->cid == second->cid || first->kind != second->kind) {
        return "MERGE";
    }
    if (second->start != first->start + first->duration) {
        return "MERGE";
    }
    long long total = first->duration + second->duration;
    if (total > MAX_TIME) {
        return "ARG";
    }
    Clip merged;
    merged.cid = new_id;
    merged.start = first->start;
    merged.duration = total;
    merged.kind = first->kind;
    merged.gain = trunc_div(
        first->gain * first->duration + second->gain * second->duration, total);
    merged.filter = first->filter;
    merged.intensity = trunc_div(
        first->intensity * first->duration + second->intensity * second->duration, total);
    merged.overlays = min(MAX_OVERLAYS, first->overlays + second->overlays);
    store.clips.erase(remove_if(store.clips.begin(), store.clips.end(),
        [&](const Clip &clip) { return clip.cid == first_id || clip.cid == second_id; }),
        store.clips.end());
    store.clips.push_back(merged);
    return "";
}

string effect_clip(Store &store, const string &cid,
                   const string &filter_name, long long intensity) {
    Clip *clip = store.find(cid);
    if (clip == nullptr) {
        return "ID";
    }
    clip->filter = filter_name;
    clip->intensity = intensity;
    return "";
}

string audio_clip(Store &store, const string &cid, long long gain) {
    Clip *clip = store.find(cid);
    if (clip == nullptr) {
        return "ID";
    }
    clip->gain = gain;
    return "";
}

string overlay_clip(Store &store, const string &cid, long long count) {
    Clip *clip = store.find(cid);
    if (clip == nullptr) {
        return "ID";
    }
    clip->overlays = count;
    return "";
}
