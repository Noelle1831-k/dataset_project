#include "app.hpp"

Stats compute_stats(const Game &game) {
    CoverageCounts counts = coverage_counts(game);
    Stats stats;
    stats.target = counts.target;
    stats.covered = counts.covered;
    stats.off = counts.off;
    stats.area = counts.area;
    stats.placed = counts.placed;
    stats.completion_bps = 0;
    if (stats.target > 0) {
        stats.completion_bps = stats.covered * 10000 / stats.target;
    }
    stats.score = stats.covered * 100 - stats.off * 30 + stats.placed * 5;
    return stats;
}

std::vector<std::string> stats_lines(const Game &game) {
    Stats stats = compute_stats(game);
    std::vector<std::string> lines;
    lines.push_back("STATS placed=" + std::to_string(stats.placed) +
                    " target=" + std::to_string(stats.target) +
                    " covered=" + std::to_string(stats.covered) +
                    " off=" + std::to_string(stats.off) +
                    " area=" + std::to_string(stats.area) +
                    " completion_bps=" + std::to_string(stats.completion_bps) +
                    " score=" + std::to_string(stats.score));
    std::vector<RankEntry> ranked = rank_pieces(game, 5);
    if (ranked.empty()) {
        lines.push_back("TOP none");
    } else {
        for (std::size_t index = 0; index < ranked.size(); ++index) {
            lines.push_back("TOP id=" + std::to_string(ranked[index].id) +
                            " score=" + std::to_string(ranked[index].score) +
                            " hit=" + std::to_string(ranked[index].hit) +
                            " off=" + std::to_string(ranked[index].off));
        }
    }
    return lines;
}

std::string completion_label(const Game &game) {
    Stats stats = compute_stats(game);
    if (stats.target == 0) {
        return "EMPTY_TARGET";
    }
    if (stats.covered == stats.target && stats.off == 0) {
        return "COMPLETE";
    }
    if (stats.completion_bps >= 7500) {
        return "NEAR";
    }
    return "PARTIAL";
}
