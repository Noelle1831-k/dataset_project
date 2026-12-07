#include "app.hpp"

using namespace std;

long long score_clip(const Clip &clip) {
    long long duration_part = clip.duration / 10;
    long long filter_part = (clip.intensity * filter_weight(clip.filter)) / 10000;
    long long overlay_part = clip.overlays * 120;
    long long audio_part = trunc_div(clip.gain, 10);
    return duration_part + filter_part + overlay_part + audio_part;
}

bool compare_ranked(const Ranked &left, const Ranked &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.clip.start != right.clip.start) {
        return left.clip.start < right.clip.start;
    }
    return left.clip.cid < right.clip.cid;
}

vector<Ranked> rank_items(const Store &store, long long limit) {
    vector<Ranked> ranked;
    for (const Clip &clip : store.clips) {
        Ranked entry;
        entry.score = score_clip(clip);
        entry.clip = clip;
        ranked.push_back(entry);
    }
    sort(ranked.begin(), ranked.end(), compare_ranked);
    if (limit < static_cast<long long>(ranked.size())) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

Clip *best_clip(Store &store) {
    Clip *best = nullptr;
    long long best_score = 0;
    for (Clip &clip : store.clips) {
        long long current = score_clip(clip);
        if (best == nullptr || current > best_score ||
            (current == best_score && clip.start < best->start) ||
            (current == best_score && clip.start == best->start && clip.cid < best->cid)) {
            best = &clip;
            best_score = current;
        }
    }
    return best;
}

int render_rank(const Store &store, long long limit) {
    vector<Ranked> ranked = rank_items(store, limit);
    cout << "RANK " << ranked.size() << "\n";
    for (const Ranked &entry : ranked) {
        cout << "R " << entry.clip.cid << " " << entry.score << "\n";
    }
    return static_cast<int>(ranked.size());
}
