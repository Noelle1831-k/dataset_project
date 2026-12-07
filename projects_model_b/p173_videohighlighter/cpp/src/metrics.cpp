#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_score(i64 total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / static_cast<i64>(count);
}

Rollup engine::video_rollup(const Video &video) {
    Rollup rollup;
    rollup.total = video.total_score();
    rollup.count = video.count();
    rollup.average = mean_score(rollup.total, rollup.count);
    return rollup;
}

string engine::format_registered(const Video &video) {
    return "OK REGISTERED " + video.id + " " + to_string(video.duration) + " 0";
}

string engine::format_added(const Video &video, const Segment &segment) {
    return "OK ADDED " + video.id + " " + segment.sid + " " + to_string(video.count());
}

string engine::format_updated(const Video &video, const Segment &segment) {
    return "OK UPDATED " + video.id + " " + segment.sid + " " + to_string(segment.score);
}

string engine::format_removed(const Video &video, const string &sid) {
    return "OK REMOVED " + video.id + " " + sid + " " + to_string(video.count());
}

string engine::format_rollback(int steps, const Registry &registry) {
    return "OK ROLLBACK " + to_string(steps) + " " + to_string(registry.video_count()) +
           " " + to_string(registry.segment_count());
}

string engine::format_reel(const Video &video, const Reel &reel) {
    i64 total_score = 0;
    for (const Segment &segment : reel.selected) {
        total_score += segment.score;
    }
    string line = "REEL " + video.id + " " + to_string(reel.used) + " " +
                  to_string(total_score) + " " + to_string(reel.selected.size());
    for (const Segment &segment : reel.selected) {
        line += " " + segment.sid;
    }
    return line;
}

vector<string> engine::format_leaderboard(const vector<RankRow> &rows) {
    if (rows.empty()) {
        return vector<string>{"OK EMPTY"};
    }
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); index += 1) {
        const RankRow &row = rows[index];
        i64 average = mean_score(row.total, row.count);
        lines.push_back("RANK " + to_string(index + 1) + " " + row.video->id + " " +
                        to_string(row.total) + " " + to_string(row.count) + " " +
                        to_string(row.video->duration) + " " + to_string(average));
    }
    return lines;
}
