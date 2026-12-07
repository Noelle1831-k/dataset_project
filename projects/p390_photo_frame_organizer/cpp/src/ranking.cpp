#include "app.hpp"

int frameCompare(const Frame *a, const Frame *b) {
    if (a->rating > b->rating) {
        return -1;
    }
    if (a->rating < b->rating) {
        return 1;
    }
    if (a->fid < b->fid) {
        return -1;
    }
    if (a->fid > b->fid) {
        return 1;
    }
    return 0;
}

static vector<Frame *> seedList(const vector<Frame *> &frames) {
    vector<Frame *> result;
    for (size_t i = 0; i < frames.size(); i += 1) {
        Frame *frame = frames[i];
        size_t pos = result.size();
        for (size_t j = 0; j < result.size(); j += 1) {
            if (frameCompare(frame, result[j]) < 0) {
                pos = j;
                break;
            }
        }
        result.insert(result.begin() + (long)pos, frame);
    }
    return result;
}

static vector<Frame *> selectTop(const vector<Frame *> &frames, int k) {
    vector<Frame *> pool = frames;
    vector<Frame *> chosen;
    while ((int)chosen.size() < k && !pool.empty()) {
        size_t best = 0;
        for (size_t i = 1; i < pool.size(); i += 1) {
            if (frameCompare(pool[i], pool[best]) < 0) {
                best = i;
            }
        }
        chosen.push_back(pool[best]);
        pool.erase(pool.begin() + (long)best);
    }
    return chosen;
}

void rankTop(Store &store, int k, string &head, vector<string> &lines) {
    lines.clear();
    if (k <= 0 || k > 100) {
        head = "ERR RANGE";
        return;
    }
    vector<Frame *> frames;
    allFrames(store, frames);
    vector<Frame *> candidates;
    if ((int)frames.size() > 64) {
        vector<Frame *> sorted = seedList(frames);
        int take = k + 8;
        if ((int)sorted.size() < take) {
            take = (int)sorted.size();
        }
        for (int i = 0; i < take; i += 1) {
            candidates.push_back(sorted[(size_t)i]);
        }
    } else {
        candidates = seedList(frames);
    }
    vector<Frame *> chosen = selectTop(candidates, k);
    int pos = 1;
    for (size_t i = 0; i < chosen.size(); i += 1) {
        char posBuffer[24];
        char rateBuffer[24];
        std::snprintf(posBuffer, sizeof(posBuffer), "%d", pos);
        std::snprintf(rateBuffer, sizeof(rateBuffer), "%d", chosen[i]->rating);
        lines.push_back("#" + string(posBuffer) + " " + chosen[i]->fid + " " + string(rateBuffer));
        pos += 1;
    }
    char countBuffer[24];
    std::snprintf(countBuffer, sizeof(countBuffer), "%d", (int)chosen.size());
    head = "RANK " + string(countBuffer);
}
