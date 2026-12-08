#include "common.h"

static int met_compare(const void *left, const void *right) {
    int64_t one = *(const int64_t *)left;
    int64_t two = *(const int64_t *)right;
    if (one < two) {
        return -1;
    }
    if (one > two) {
        return 1;
    }
    return 0;
}

static int64_t met_median(int64_t *values, int count) {
    int middle;
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t met_p90(int64_t *values, int count) {
    int64_t index;
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare);
    index = (9 * (int64_t)count - 1) / 10;
    if (index >= count) {
        index = count - 1;
    }
    return values[(int)index];
}

void met_summarize(const Registry *registry, ReportStats *stats) {
    int64_t score_total = 0;
    int64_t risk_total = 0;
    int64_t *scores;
    int index;
    memset(stats, 0, sizeof(*stats));
    stats->count = registry->tile_count;
    stats->used = registry->used;
    stats->links = registry->link_count;
    scores = (int64_t *)malloc(sizeof(int64_t) *
                               (size_t)(stats->count > 0 ? stats->count : 1));
    if (scores == NULL) {
        return;
    }
    for (index = 0; index < stats->count; ++index) {
        const Tile *tile = &registry->tiles[index];
        int links = reg_degree(registry, tile->id);
        scores[index] = dom_score(tile, links);
        score_total += scores[index];
        stats->value_total += tile->value;
        risk_total += tile->risk;
        if (tile->risk >= 60) {
            stats->high_risk += 1;
        }
        if (links == 0) {
            stats->isolated += 1;
        }
        stats->kind_counts[(int)tile->kind] += 1;
    }
    if (stats->count > 0) {
        stats->risk_average = (int)(risk_total / stats->count);
        stats->mean = score_total / stats->count;
    }
    stats->median = met_median(scores, stats->count);
    stats->p90 = met_p90(scores, stats->count);
    free(scores);
}

bool met_report(const Registry *registry, LineList *lines,
                char *error, size_t cap) {
    ReportStats stats;
    (void)error;
    (void)cap;
    met_summarize(registry, &stats);
    lex_lines_add(lines, "REPORT cells=%d budget_used=%d links=%d",
                  stats.count, stats.used, stats.links);
    lex_lines_add(lines, "REPORT value_total=%" PRId64 " risk_avg=%d",
                  stats.value_total, stats.risk_average);
    lex_lines_add(lines, "REPORT score_mean=%" PRId64
                  " score_median=%" PRId64 " score_p90=%" PRId64,
                  stats.mean, stats.median, stats.p90);
    lex_lines_add(lines, "REPORT high_risk=%d isolated=%d",
                  stats.high_risk, stats.isolated);
    lex_lines_add(lines, "REPORT kind room=%d corridor=%d trap=%d treasure=%d",
                  stats.kind_counts[0], stats.kind_counts[1],
                  stats.kind_counts[2], stats.kind_counts[3]);
    return true;
}
