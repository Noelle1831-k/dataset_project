#include "app.hpp"

StatsSummary summarize(const std::vector<Match> &matches) {
    StatsSummary summary;
    summary.count = static_cast<int>(matches.size());
    for (std::size_t index = 0; index < matches.size(); ++index) {
        summary.goals += matches[index].goals;
        summary.assists += matches[index].assists;
        summary.minutes += matches[index].minutes;
    }
    int rating_sum = 0;
    for (std::size_t index = 0; index < matches.size(); ++index) {
        rating_sum += matches[index].rating;
    }
    if (summary.count > 0) {
        summary.average = rating_sum / summary.count;
    } else {
        summary.average = 0;
    }
    BestMatch best = best_match(matches);
    if (best.found) {
        summary.best_id = best.record.id;
        summary.best_score = best.score;
    } else {
        summary.best_id = "-";
        summary.best_score = 0;
    }
    return summary;
}

std::string format_stats(const StatsSummary &summary) {
    return "STATS " + std::to_string(summary.count) + " " +
           std::to_string(summary.goals) + " " +
           std::to_string(summary.assists) + " " +
           std::to_string(summary.minutes) + " " +
           std::to_string(summary.average) + " " +
           summary.best_id + " " + std::to_string(summary.best_score);
}
