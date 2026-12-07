#include "common.hpp"

using namespace std;
using namespace engine;

string engine::met_render_scene(const string &prefix, const Scene &scene) {
    ostringstream out;
    out << prefix << " id=" << scene.ident << " start=" << scene.start << " end=" << scene.end
        << " dur=" << scene.duration() << " score=" << scene.score << " label=" << scene.label;
    return out.str();
}

i64 engine::met_median(vector<i64> scores) {
    if (scores.empty()) {
        return 0;
    }
    sort(scores.begin(), scores.end());
    size_t count = scores.size();
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

i64 engine::met_percentile_90(const vector<i64> &scores) {
    if (scores.empty()) {
        return 0;
    }
    size_t index = (scores.size() * 9 + 9) / 10 - 1;
    return scores[index];
}

ReportStats engine::met_summarize(const vector<Scene> &scenes) {
    ReportStats stats;
    vector<i64> scores;
    i64 total_score = 0;
    for (const Scene &scene : scenes) {
        scores.push_back(scene.score);
        total_score += scene.score;
        stats.total_duration += scene.duration();
    }
    sort(scores.begin(), scores.end());
    stats.count = static_cast<i64>(scores.size());
    stats.mean_score = stats.count == 0 ? 0 : total_score / stats.count;
    stats.median_score = met_median(scores);
    stats.p90_score = met_percentile_90(scores);
    for (i64 score : scores) {
        i64 distance = score >= stats.mean_score ? score - stats.mean_score
                                                 : stats.mean_score - score;
        if (distance >= OUTLIER_DISTANCE) {
            stats.outliers += 1;
        }
    }
    return stats;
}

string engine::met_render_report(const ReportStats &stats) {
    ostringstream out;
    out << "REPORT count=" << stats.count << " total_duration=" << stats.total_duration
        << " mean_score=" << stats.mean_score << " median_score=" << stats.median_score
        << " p90_score=" << stats.p90_score << " outliers=" << stats.outliers;
    return out.str();
}
