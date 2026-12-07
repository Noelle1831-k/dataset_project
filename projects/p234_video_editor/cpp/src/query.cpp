#include "app.hpp"

using namespace std;

bool clip_intersects(const Clip &clip, long long low, long long high) {
    return clip.start <= high && clip.end() >= low;
}

bool compare_clips(const Clip &left, const Clip &right) {
    if (left.start != right.start) {
        return left.start < right.start;
    }
    return left.cid < right.cid;
}

vector<Clip> collect_range(const Store &store, long long low, long long high) {
    vector<Clip> selected;
    for (const Clip &clip : store.clips) {
        if (clip_intersects(clip, low, high)) {
            selected.push_back(clip);
        }
    }
    sort(selected.begin(), selected.end(), compare_clips);
    return selected;
}

int render_query(const Store &store, long long low, long long high) {
    vector<Clip> selected = collect_range(store, low, high);
    long long total = 0;
    for (const Clip &clip : selected) {
        total += clip.duration;
    }
    cout << "QUERY " << selected.size() << " " << total << "\n";
    for (const Clip &clip : selected) {
        cout << "C " << clip.cid << " " << clip.start << " " << clip.duration << " "
             << clip.kind << " " << clip.gain << " " << clip.filter << " "
             << clip.intensity << " " << clip.overlays << "\n";
    }
    return static_cast<int>(selected.size());
}

vector<Clip> filtered_clips(const Store &store) {
    vector<Clip> result;
    for (const Clip &clip : store.clips) {
        if (clip.filter != "none") {
            result.push_back(clip);
        }
    }
    return result;
}

int kind_count(const Store &store, char kind) {
    int count = 0;
    for (const Clip &clip : store.clips) {
        if (clip.kind == kind) {
            count += 1;
        }
    }
    return count;
}
