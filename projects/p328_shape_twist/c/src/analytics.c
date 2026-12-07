#include "app.h"

Stats compute_stats(const Engine *engine) {
    Stats stats;
    memset(&stats, 0, sizeof(Stats));
    stats.pieces = engine->piece_count;
    int cell_sum = 0;
    for (int i = 0; i < engine->piece_count; i++) {
        Piece *piece = &engine->pieces[i];
        if (piece->kind == 'S') {
            stats.kind_s++;
        } else if (piece->kind == 'T') {
            stats.kind_t++;
        } else if (piece->kind == 'C') {
            stats.kind_c++;
        }
        cell_sum += piece->cell_count;
        if (piece->placed) {
            stats.placed++;
        }
    }
    stats.remaining = stats.pieces - stats.placed;
    stats.targets = target_count(engine);
    stats.covered = covered_count(engine);
    if (stats.targets > 0) {
        stats.coverage = stats.covered * 10000 / stats.targets;
    }
    if (stats.pieces > 0) {
        stats.mean_cells = cell_sum / stats.pieces;
    }
    stats.history = history_depth(engine);
    return stats;
}

void format_stats(const Stats *stats, char *out, size_t size) {
    snprintf(out, size,
        "STATS pieces=%d placed=%d remaining=%d target=%d covered=%d coverage=%d history=%d S=%d T=%d C=%d mean_cells=%d",
        stats->pieces, stats->placed, stats->remaining, stats->targets,
        stats->covered, stats->coverage, stats->history, stats->kind_s,
        stats->kind_t, stats->kind_c, stats->mean_cells);
}
