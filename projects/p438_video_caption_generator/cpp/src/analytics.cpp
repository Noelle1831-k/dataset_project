/* Aggregate report metrics: totals, floored means, integer medians. */

#include "app.hpp"

Metrics summarise(const Store &store) {
    Metrics metrics;
    metrics.videos = 0;
    metrics.generated = 0;
    metrics.segs = 0;
    metrics.dur = 0;
    metrics.mean = 0;
    metrics.median = 0;
    metrics.over = 0;
    metrics.words = 0;
    vector<long long> lengths;
    long long score_sum = 0;
    for (const Video &video : all_videos(store)) {
        metrics.videos += 1;
        metrics.dur += video.dur;
        if (video.generated) {
            metrics.generated += 1;
            score_sum += video.score;
        }
        for (const Segment &seg : video.segs) {
            long long span = seg.end - seg.start;
            lengths.push_back(span);
            metrics.segs += 1;
            istringstream splitter(seg.text);
            string word;
            while (splitter >> word) {
                metrics.words += 1;
            }
            if (static_cast<long long>(seg.text.size()) > char_budget(span)) {
                metrics.over += 1;
            }
        }
    }
    if (metrics.generated > 0) {
        metrics.mean = score_sum / metrics.generated;
    }
    if (!lengths.empty()) {
        sort(lengths.begin(), lengths.end());
        size_t count = lengths.size();
        size_t mid = count / 2;
        if (count % 2 == 1) {
            metrics.median = lengths[mid];
        } else {
            metrics.median = (lengths[mid - 1] + lengths[mid]) / 2;
        }
    }
    return metrics;
}

string format_stats(const Metrics &metrics) {
    return "OK STATS " + to_string(metrics.videos) + " " +
           to_string(metrics.generated) + " " + to_string(metrics.segs) + " " +
           to_string(metrics.dur) + " " + to_string(metrics.mean) + " " +
           to_string(metrics.median) + " " + to_string(metrics.over) + " " +
           to_string(metrics.words);
}

vector<string> handle_stats(Store &store, const vector<string> &args) {
    if (!args.empty()) {
        return vector<string>{"ERR ARG"};
    }
    return vector<string>{format_stats(summarise(store))};
}
