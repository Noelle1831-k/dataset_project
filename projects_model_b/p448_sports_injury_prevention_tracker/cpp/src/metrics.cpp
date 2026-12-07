#include "common.hpp"
using namespace std;
using namespace engine;

Summary engine::summarize(const vector<Episode>& episodes) {
    Summary summary;
    vector<i64> days;
    i64 severity_total = 0;
    for (const Episode& episode : episodes) {
        summary.total += 1;
        severity_total += episode.severity;
        days.push_back(episode.days);
        string status = status_for(episode.progress);
        if (status == "open") {
            summary.open += 1;
        } else if (status == "rehab") {
            summary.rehab += 1;
        } else {
            summary.cleared += 1;
        }
    }
    if (summary.total > 0) {
        summary.avg_severity = severity_total / summary.total;
        sort(days.begin(), days.end());
        size_t middle = static_cast<size_t>(summary.total / 2);
        if (summary.total % 2 == 1) {
            summary.median_days = days[middle];
        } else {
            summary.median_days = (days[middle - 1] + days[middle]) / 2;
        }
    }
    return summary;
}

string engine::format_episode(const Episode& episode) {
    return "EP " + episode.episode_id + " athlete=" + episode.athlete_id +
           " injury=" + episode.injury + " severity=" + to_string(episode.severity) +
           " days=" + to_string(episode.days) + " status=" +
           status_for(episode.progress) + " progress=" + to_string(episode.progress);
}

string engine::format_rank(i64 rank, const string& athlete_id, i64 score,
                           const Summary& stats) {
    return "RANK " + to_string(rank) + " " + athlete_id + " score=" + to_string(score) +
           " open=" + to_string(stats.open) + " rehab=" + to_string(stats.rehab) +
           " cleared=" + to_string(stats.cleared);
}
