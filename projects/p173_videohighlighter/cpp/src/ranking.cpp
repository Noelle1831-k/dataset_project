#include "app.hpp"

#include <algorithm>

using namespace std;

int clip_duration(const Clip &clip) {
    return clip.end - clip.start;
}

bool rank_less(const Clip &a, const Clip &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    int span_a = clip_duration(a);
    int span_b = clip_duration(b);
    if (span_a != span_b) {
        return span_a < span_b;
    }
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return id_less(a.id, b.id);
}

bool overlaps(const Clip &a, const Clip &b) {
    if (a.start >= b.end) {
        return false;
    }
    if (b.start >= a.end) {
        return false;
    }
    return true;
}

vector<Clip> eligible(const Store &store) {
    vector<Clip> pool;
    vector<string> ids = sorted_ids(store);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Clip *clip = find_clip(store, ids[i]);
        if (clip == NULL) {
            continue;
        }
        if (clip->score >= store.min_score) {
            pool.push_back(*clip);
        }
    }
    sort(pool.begin(), pool.end(), rank_less);
    return pool;
}

vector<string> cmd_build(const Store &store, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    vector<Clip> pool = eligible(store);
    vector<Clip> chosen;
    int total = 0;
    for (size_t i = 0; i < pool.size(); i += 1) {
        const Clip &clip = pool[i];
        if (static_cast<int>(chosen.size()) >= store.max_clips) {
            break;
        }
        if (total >= store.target_ms) {
            break;
        }
        int span = clip_duration(clip);
        if (total + span > store.target_ms) {
            continue;
        }
        bool clash = false;
        for (size_t j = 0; j < chosen.size(); j += 1) {
            if (overlaps(clip, chosen[j])) {
                clash = true;
                break;
            }
        }
        if (clash) {
            continue;
        }
        chosen.push_back(clip);
        total += span;
    }
    int score_sum = 0;
    for (size_t i = 0; i < chosen.size(); i += 1) {
        score_sum += chosen[i].score;
    }
    int count = static_cast<int>(chosen.size());
    int avg = 0;
    if (count > 0) {
        avg = score_sum / count;
    }
    int skipped = clip_count(store) - count;
    out.push_back("REEL " + to_string(count) + " " + to_string(total) + " " + to_string(score_sum) + " " + to_string(avg) + " " + to_string(skipped));
    for (size_t i = 0; i < chosen.size(); i += 1) {
        const Clip &clip = chosen[i];
        out.push_back("H " + clip.id + " " + to_string(clip.start) + " " + to_string(clip.end) + " " + to_string(clip.score));
    }
    return out;
}
