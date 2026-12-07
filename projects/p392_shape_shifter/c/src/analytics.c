#include "app.h"

Stats compute_stats(const Game *game) {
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

void print_stats(const Game *game) {
    Stats stats = compute_stats(game);
    printf("STATS placed=%d target=%d covered=%d off=%d area=%d completion_bps=%d score=%d\n",
           stats.placed, stats.target, stats.covered, stats.off,
           stats.area, stats.completion_bps, stats.score);
    RankEntry ranked[5];
    int count = rank_pieces(game, ranked, 5);
    if (count == 0) {
        printf("TOP none\n");
    } else {
        for (int index = 0; index < count; ++index) {
            printf("TOP id=%d score=%d hit=%d off=%d\n",
                   ranked[index].id, ranked[index].score,
                   ranked[index].hit, ranked[index].off);
        }
    }
}

const char *completion_label(const Game *game) {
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
