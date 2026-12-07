#include "app.hpp"

static long long totalOf(const vector<Frame *> &frames) {
    long long total = 0;
    for (size_t i = 0; i < frames.size(); i += 1) {
        total += (long long)frames[i]->rating;
    }
    return total;
}

static long long meanFloor(const vector<Frame *> &frames) {
    if (frames.empty()) {
        return 0;
    }
    return totalOf(frames) / (long long)frames.size();
}

static long long medianFloor(const vector<Frame *> &frames) {
    if (frames.empty()) {
        return 0;
    }
    vector<int> values;
    for (size_t i = 0; i < frames.size(); i += 1) {
        values.push_back(frames[i]->rating);
    }
    for (size_t i = 0; i < values.size(); i += 1) {
        size_t best = i;
        for (size_t j = i + 1; j < values.size(); j += 1) {
            if (values[j] < values[best]) {
                best = j;
            }
        }
        if (best != i) {
            int tmp = values[i];
            values[i] = values[best];
            values[best] = tmp;
        }
    }
    int n = (int)values.size();
    if (n % 2 == 1) {
        return (long long)values[(size_t)(n / 2)];
    }
    long long low = (long long)values[(size_t)(n / 2 - 1)];
    long long high = (long long)values[(size_t)(n / 2)];
    return (low + high) / 2;
}

static int outlierCount(const vector<Frame *> &frames, int threshold) {
    int total = 0;
    for (size_t i = 0; i < frames.size(); i += 1) {
        if (frames[i]->rating >= threshold) {
            total += 1;
        }
    }
    return total;
}

void computeStats(Store &store, string &line, string &detail) {
    vector<Frame *> frames;
    allFrames(store, frames);
    long long mean = meanFloor(frames);
    long long median = medianFloor(frames);
    int hot = outlierCount(frames, 8000);
    char buffer[32];
    string stats = "STATS";
    std::snprintf(buffer, sizeof(buffer), "%d", (int)frames.size());
    stats += " " + string(buffer);
    std::snprintf(buffer, sizeof(buffer), "%d", (int)store.catOrder.size());
    stats += " " + string(buffer);
    std::snprintf(buffer, sizeof(buffer), "%lld", store.tagsTotal);
    stats += " " + string(buffer);
    std::snprintf(buffer, sizeof(buffer), "%lld", store.applied);
    stats += " " + string(buffer);
    std::snprintf(buffer, sizeof(buffer), "%lld", mean);
    stats += " " + string(buffer);
    std::snprintf(buffer, sizeof(buffer), "%lld", median);
    stats += " " + string(buffer);
    line = stats;
    string tail = "HOT ";
    std::snprintf(buffer, sizeof(buffer), "%d", hot);
    tail += string(buffer) + " MEAN ";
    std::snprintf(buffer, sizeof(buffer), "%lld", mean);
    tail += string(buffer) + " MEDIAN ";
    std::snprintf(buffer, sizeof(buffer), "%lld", median);
    tail += string(buffer);
    detail = tail;
}
