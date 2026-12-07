#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::intervals_conflict(const Segment &left, const Segment &right) {
    return left.start < right.end && right.start < left.end;
}

Reel engine::select_reel(const Video &video, i64 budget) {
    vector<Segment> ordered;
    for (const auto &entry : video.segments) {
        ordered.push_back(entry.second);
    }
    sort(ordered.begin(), ordered.end(), [](const Segment &left, const Segment &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.length() != right.length()) {
            return left.length() < right.length();
        }
        if (left.start != right.start) {
            return left.start < right.start;
        }
        return left.sid < right.sid;
    });
    Reel reel;
    for (const Segment &segment : ordered) {
        if (segment.length() > budget - reel.used) {
            continue;
        }
        bool blocked = false;
        for (const Segment &picked : reel.selected) {
            if (intervals_conflict(segment, picked)) {
                blocked = true;
                break;
            }
        }
        if (blocked) {
            continue;
        }
        reel.selected.push_back(segment);
        reel.used += segment.length();
    }
    sort(reel.selected.begin(), reel.selected.end(),
         [](const Segment &left, const Segment &right) {
             if (left.start != right.start) {
                 return left.start < right.start;
             }
             return left.sid < right.sid;
         });
    return reel;
}

vector<RankRow> engine::rank_videos(const Registry &registry, int top_k, i64 min_total,
                                   int min_segments) {
    vector<RankRow> rows;
    for (const auto &entry : registry.videos) {
        const Video &video = entry.second;
        i64 total = video.total_score();
        int count = video.count();
        if (total >= min_total && count >= min_segments) {
            rows.push_back(RankRow{&video, total, count});
        }
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.total != right.total) {
            return left.total > right.total;
        }
        if (left.count != right.count) {
            return left.count > right.count;
        }
        return left.video->id < right.video->id;
    });
    if (rows.size() > static_cast<size_t>(top_k)) {
        rows.resize(static_cast<size_t>(top_k));
    }
    return rows;
}
