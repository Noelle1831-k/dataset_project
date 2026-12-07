#include "app.hpp"

using namespace std;

long long duration_median(const Store &store) {
    if (store.clips.empty()) {
        return 0;
    }
    vector<long long> values;
    for (const Clip &clip : store.clips) {
        values.push_back(clip.duration);
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void render_stats(const Store &store) {
    long long count = static_cast<long long>(store.clips.size());
    long long total = 0;
    long long overlays = 0;
    long long audio_sum = 0;
    for (const Clip &clip : store.clips) {
        total += clip.duration;
        overlays += clip.overlays;
        audio_sum += clip.gain;
    }
    long long average = count == 0 ? 0 : total / count;
    long long median = duration_median(store);
    long long filtered = static_cast<long long>(filtered_clips(store).size());
    Store view = store;
    Clip *best = best_clip(view);
    string best_id = best == nullptr ? "-" : best->cid;
    cout << "STATS " << count << " " << total << " " << average << " " << median
         << " " << overlays << " " << audio_sum << " " << filtered << " " << best_id << "\n";
}

long long render_export(const Store &store, long long low, long long high) {
    vector<Clip> selected = collect_range(store, low, high);
    long long source_duration = 0;
    long long cost = 0;
    for (const Clip &clip : selected) {
        source_duration += clip.duration;
        cost += clip.duration;
        cost += (clip.duration * clip.intensity) / 20000;
        cost += clip.overlays * 500;
        cost += (clip.gain >= 0 ? clip.gain : -clip.gain) * 2;
    }
    cout << "EXPORT " << selected.size() << " " << source_duration << " " << cost << "\n";
    return cost;
}
