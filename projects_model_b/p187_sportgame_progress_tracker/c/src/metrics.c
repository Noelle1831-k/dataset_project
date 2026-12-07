#include "common.h"

static int int_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    return (left > right) - (left < right);
}

static int performance_sequence_compare(const void *left_ptr, const void *right_ptr) {
    const Performance *left = (const Performance *)left_ptr;
    const Performance *right = (const Performance *)right_ptr;
    return (left->seq > right->seq) - (left->seq < right->seq);
}

StatusCode met_calculate(const Athlete *athlete, ReportStats *stats) {
    if (athlete->record_count <= 0) {
        return ST_EMPTY;
    }
    Performance ordered[MAX_RECORDS];
    int64_t scores[MAX_RECORDS];
    int count = athlete->record_count;
    int64_t total = 0;
    int64_t minutes = 0;
    memcpy(ordered, athlete->records, sizeof(Performance) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(Performance), performance_sequence_compare);
    for (int index = 0; index < count; ++index) {
        scores[index] = ordered[index].score;
        total += ordered[index].score;
        minutes += ordered[index].minutes;
    }
    qsort(scores, (size_t)count, sizeof(int64_t), int_compare);
    memset(stats, 0, sizeof(*stats));
    stats->games = count;
    stats->total = total;
    stats->mean = total / count;
    if (count % 2 == 0) {
        stats->median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
    } else {
        stats->median = scores[count / 2];
    }
    stats->best = scores[count - 1];
    stats->worst = scores[0];
    stats->spread = stats->best - stats->worst;
    stats->consistency = 10000 - stats->spread * 10;
    stats->minutes = minutes;
    stats->delta = ordered[count - 1].score - ordered[0].score;
    for (int index = 0; index < count; ++index) {
        if (scores[index] * 5 < stats->mean * 4) {
            stats->outliers += 1;
        }
    }
    return ST_OK;
}

void met_format_report(const Athlete *athlete, const ReportStats *stats, Response *response) {
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "REPORT athlete=%s sport=%s games=%" PRId64 " total=%" PRId64
             " mean=%" PRId64 " median=%" PRId64 " best=%" PRId64
             " worst=%" PRId64 " spread=%" PRId64 " consistency=%" PRId64
             " minutes=%" PRId64 " delta=%" PRId64 " outliers=%" PRId64,
             athlete->athlete_id, athlete->sport, stats->games, stats->total,
             stats->mean, stats->median, stats->best, stats->worst,
             stats->spread, stats->consistency, stats->minutes,
             stats->delta, stats->outliers);
    resp_add(response, line);
}

void met_format_rank(const char *sport, const Ranking *ranking, Response *response) {
    char line[LINE_CAP];
    snprintf(line, sizeof(line), "RANK sport=%s count=%d", sport, ranking->total);
    resp_add(response, line);
    for (int index = 0; index < ranking->row_count; ++index) {
        const RankRow *row = &ranking->rows[index];
        snprintf(line, sizeof(line),
                 "RANK pos=%d athlete=%s best=%" PRId64 " total=%" PRId64 " games=%d",
                 index + 1, row->athlete, row->best, row->total, row->games);
        resp_add(response, line);
    }
}
