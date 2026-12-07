#include "common.h"

static const char *REPORT_OPTIONAL[] = {"id"};

void met_compute(const int64_t *values, int count, Stats *stats) {
    memset(stats, 0, sizeof(*stats));
    if (count <= 0) {
        return;
    }
    int64_t ordered[MAX_JOURNAL];
    int size = count < MAX_JOURNAL ? count : MAX_JOURNAL;
    for (int index = 0; index < size; ++index) {
        ordered[index] = values[index];
    }
    for (int index = 1; index < size; ++index) {
        int64_t key = ordered[index];
        int position = index - 1;
        while (position >= 0 && ordered[position] > key) {
            ordered[position + 1] = ordered[position];
            position -= 1;
        }
        ordered[position + 1] = key;
    }
    int64_t total = 0;
    for (int index = 0; index < size; ++index) {
        total += ordered[index];
    }
    stats->mean = total / size;
    if (size % 2 == 1) {
        stats->median = ordered[size / 2];
    } else {
        stats->median = (ordered[size / 2 - 1] + ordered[size / 2]) / 2;
    }
    int rank = (9 * size + 9) / 10 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= size) {
        rank = size - 1;
    }
    stats->p90 = ordered[rank];
    for (int index = 0; index < size; ++index) {
        if (ordered[index] > 2 * stats->mean) {
            stats->outliers += 1;
        }
    }
}

StatusCode met_report(Registry *reg, const Journal *journal, const Args *args,
                      char *out, size_t cap) {
    StatusCode status = ST_OK;
    if (!lex_require_keys(args, NULL, 0, REPORT_OPTIONAL, 1, &status)) {
        return status;
    }
    int64_t gains[MAX_JOURNAL];
    const char *id = lex_arg(args, "id");
    if (id != NULL) {
        if (!lex_id_valid(id)) {
            return ST_BAD_ARG;
        }
        const Hunter *hunter = reg_find_hunter_const(reg, id);
        if (hunter == NULL) {
            return ST_NO_HUNTER;
        }
        int count = jrn_score_gains(journal, id, gains, MAX_JOURNAL);
        Stats stats;
        met_compute(gains, count, &stats);
        snprintf(out, cap,
                 "REPORT %s OK weapon=%s armor=%s rank=%d hunts=%d"
                 " score=%" PRId64 " coins=%" PRId64
                 " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
                 " outliers=%d",
                 id, dom_weapon_name(hunter->weapon),
                 dom_armor_name(hunter->armor), hunter->rank, hunter->hunts,
                 hunter->score, hunter->coins, stats.mean, stats.median,
                 stats.p90, stats.outliers);
        return ST_OK;
    }
    int count = jrn_score_gains(journal, NULL, gains, MAX_JOURNAL);
    Stats stats;
    met_compute(gains, count, &stats);
    snprintf(out, cap,
             "REPORT hunters=%d hunts_total=%" PRId64
             " score_total=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " outliers=%d",
             reg_hunter_count(reg), reg_total_hunts(reg), reg_total_score(reg),
             stats.mean, stats.median, stats.p90, stats.outliers);
    return ST_OK;
}
