#include "app.hpp"

#include <algorithm>

using namespace std;

int interval_pairs(const vector<Clip> &clips) {
    int pairs = 0;
    size_t n = clips.size();
    size_t i = 0;
    while (i < n) {
        size_t j = i + 1;
        while (j < n) {
            const Clip &a = clips[i];
            const Clip &b = clips[j];
            if (a.start < b.end && b.start < a.end) {
                pairs += 1;
            }
            j += 1;
        }
        i += 1;
    }
    return pairs;
}

int median_score(vector<int> scores) {
    size_t n = scores.size();
    if (n == 0) {
        return -1;
    }
    sort(scores.begin(), scores.end());
    if (n % 2 == 1) {
        return scores[n / 2];
    }
    int lo = scores[n / 2 - 1];
    int hi = scores[n / 2];
    return (lo + hi) / 2;
}

vector<string> cmd_stats(const Store &store, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    vector<Clip> clips;
    vector<string> ids = sorted_ids(store);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Clip *clip = find_clip(store, ids[i]);
        if (clip != NULL) {
            clips.push_back(*clip);
        }
    }
    int n = static_cast<int>(clips.size());
    int total = 0;
    int score_sum = 0;
    int lo = -1;
    int hi = -1;
    vector<int> scores;
    for (size_t i = 0; i < clips.size(); i += 1) {
        const Clip &clip = clips[i];
        total += clip_duration(clip);
        score_sum += clip.score;
        scores.push_back(clip.score);
        if (lo < 0 || clip.score < lo) {
            lo = clip.score;
        }
        if (hi < 0 || clip.score > hi) {
            hi = clip.score;
        }
    }
    int avg = 0;
    if (n > 0) {
        avg = score_sum / n;
    }
    int med = median_score(scores);
    int pairs = interval_pairs(clips);
    out.push_back("STATS " + to_string(n) + " " + to_string(total) + " " + to_string(lo) + " " + to_string(hi) + " " + to_string(avg) + " " + to_string(med) + " " + to_string(pairs));
    return out;
}
