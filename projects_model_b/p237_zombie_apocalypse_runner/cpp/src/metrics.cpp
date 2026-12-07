#include "common.hpp"

namespace engine {
namespace {

const i64 LOW_HEALTH = 25;

i64 median(std::vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

i64 percentile(std::vector<i64> values, int pct) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t index = static_cast<size_t>((pct * static_cast<int>(values.size() - 1)) / 100);
    return values[index];
}

}  // namespace

Summary summarize(const std::vector<Runner> &runners) {
    Summary summary;
    summary.total = static_cast<i64>(runners.size());
    std::vector<i64> distances;
    distances.reserve(runners.size());
    for (const Runner &runner : runners) {
        distances.push_back(runner.distance);
        if (runner.status == "ACTIVE") {
            summary.active += 1;
        } else if (runner.status == "DOWNED") {
            summary.downed += 1;
        } else {
            summary.extracted += 1;
        }
        summary.kills_total += runner.kills;
        summary.supplies_total += runner.supplies;
        summary.score_total += runner.score;
        if (runner.score > summary.best_score) {
            summary.best_score = runner.score;
        }
        summary.distance_total += runner.distance;
    }
    summary.distance_avg = summary.total == 0 ? 0 : summary.distance_total / summary.total;
    summary.distance_median = median(distances);
    summary.distance_p90 = percentile(distances, 90);
    return summary;
}

std::vector<std::string> render_report(const Summary &summary,
                                       const std::vector<const Runner *> &board) {
    std::vector<std::string> lines;
    lines.push_back("REPORT total=" + std::to_string(summary.total) +
                    " active=" + std::to_string(summary.active) +
                    " downed=" + std::to_string(summary.downed) +
                    " extracted=" + std::to_string(summary.extracted));
    lines.push_back("STATS distance_total=" + std::to_string(summary.distance_total) +
                    " distance_avg=" + std::to_string(summary.distance_avg) +
                    " distance_median=" + std::to_string(summary.distance_median) +
                    " distance_p90=" + std::to_string(summary.distance_p90) +
                    " kills_total=" + std::to_string(summary.kills_total) +
                    " supplies_total=" + std::to_string(summary.supplies_total) +
                    " score_total=" + std::to_string(summary.score_total) +
                    " best_score=" + std::to_string(summary.best_score));
    i64 rank = 0;
    for (const Runner *runner : board) {
        rank += 1;
        lines.push_back("LEADERBOARD rank=" + std::to_string(rank) +
                        " runner=" + runner->rid +
                        " score=" + std::to_string(runner->score) +
                        " dist=" + std::to_string(runner->distance) +
                        " kills=" + std::to_string(runner->kills));
    }
    return lines;
}

std::vector<std::string> render_filter(const std::vector<const Runner *> &hits) {
    std::vector<std::string> lines;
    for (const Runner *runner : hits) {
        lines.push_back("FILTER runner=" + runner->rid +
                        " class=" + runner->archetype +
                        " status=" + runner->status +
                        " dist=" + std::to_string(runner->distance) +
                        " score=" + std::to_string(runner->score));
    }
    lines.push_back("TOTAL matches=" + std::to_string(static_cast<i64>(hits.size())));
    return lines;
}

std::string render_inspect(const Runner &runner) {
    std::string alert = runner.health <= LOW_HEALTH ? "LOW" : "OK";
    return "INSPECT runner=" + runner.rid +
           " class=" + runner.archetype +
           " status=" + runner.status +
           " pace=" + std::to_string(runner.pace) +
           " health=" + std::to_string(runner.health) +
           " stamina=" + std::to_string(runner.stamina) +
           " supplies=" + std::to_string(runner.supplies) +
           " dist=" + std::to_string(runner.distance) +
           " kills=" + std::to_string(runner.kills) +
           " score=" + std::to_string(runner.score) +
           " alert=" + alert;
}

}  // namespace engine
