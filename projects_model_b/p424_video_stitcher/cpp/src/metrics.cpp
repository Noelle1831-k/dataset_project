#include "common.hpp"
using namespace std;
namespace engine {

string met_render_clip(const Clip& clip) {
    return "CLIP id=" + clip.id + " duration=" + to_string(clip.duration) +
        " fps=" + to_string(clip.fps) + " res=" + to_string(clip.width) + "x" +
        to_string(clip.height) + " bitrate=" + to_string(clip.bitrate) +
        " quality=" + to_string(clip.quality);
}

string met_render_project(const Project& project) {
    string joined;
    for (size_t i = 0; i < project.clipIds.size(); ++i) {
        if (i) joined += ",";
        joined += project.clipIds[i];
    }
    return "PROJECT id=" + project.id + " clips=" + joined + " mode=" + project.mode +
        " total=" + to_string(project.total) + " smooth=" + to_string(project.smooth) +
        " overlap=" + to_string(project.requested) + " clamped=" +
        to_string(project.clamped) + " alerts=" + project.alerts;
}

string met_render_rank(int rank, const string& pid, i64 value) {
    return "RANK rank=" + to_string(rank) + " project=" + pid + " value=" + to_string(value);
}

Stats met_summarize(const vector<i64>& values) {
    Stats stats;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    stats.count = static_cast<int>(ordered.size());
    if (ordered.empty()) return stats;
    i64 total = 0;
    for (i64 value : ordered) total += value;
    stats.mean = total / stats.count;
    size_t middle = ordered.size() / 2;
    stats.median = ordered.size() % 2 ? ordered[middle] :
        (ordered[middle - 1] + ordered[middle]) / 2;
    stats.p90 = ordered[((ordered.size() - 1) * 90) / 100];
    i64 deviation = 0;
    for (i64 value : ordered) deviation += llabs(value - stats.mean);
    i64 mad = deviation / stats.count;
    if (mad != 0) {
        for (i64 value : ordered) if (llabs(value - stats.mean) > 2 * mad) ++stats.outliers;
    }
    return stats;
}

string met_render_stats(const string& scope, const string& metric, const Stats& stats) {
    return "OK QUERY mode=stats scope=" + scope + " metric=" + metric +
        " count=" + to_string(stats.count) + " mean=" + to_string(stats.mean) +
        " median=" + to_string(stats.median) + " p90=" + to_string(stats.p90) +
        " outliers=" + to_string(stats.outliers);
}
}
