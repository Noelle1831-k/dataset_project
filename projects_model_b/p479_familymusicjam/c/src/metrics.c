#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int64_t *met_column(const Track *tracks, int count, bool use_bars) {
    if (count == 0) {
        return NULL;
    }
    int64_t *values = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (values == NULL) {
        return NULL;
    }
    for (int i = 0; i < count; i += 1) {
        values[i] = use_bars ? tracks[i].bars : tracks[i].tempo;
    }
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_i64);
    return values;
}

int64_t met_mean_score(const Track *tracks, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; i += 1) {
        total += dom_track_score(&tracks[i]);
    }
    if (count == 0) {
        return 0;
    }
    return total / (int64_t)count;
}

int64_t met_median_bars(const Track *tracks, int count) {
    int64_t *values = met_column(tracks, count, true);
    if (values == NULL) {
        return 0;
    }
    const int64_t result = values[(count - 1) / 2];
    free(values);
    return result;
}

int64_t met_p90_tempo(const Track *tracks, int count) {
    int64_t *values = met_column(tracks, count, false);
    if (values == NULL) {
        return 0;
    }
    int64_t index = ((9 * (int64_t)count + 9) / 10) - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= (int64_t)count) {
        index = (int64_t)count - 1;
    }
    const int64_t result = values[(int)index];
    free(values);
    return result;
}

int64_t met_outlier_count(const Track *tracks, int count, int64_t mean) {
    int64_t outliers = 0;
    for (int i = 0; i < count; i += 1) {
        const int64_t score = dom_track_score(&tracks[i]);
        if (score * 2 < mean || score > mean * 2) {
            outliers += 1;
        }
    }
    return outliers;
}

int64_t met_harmony_bps(const Track *tracks, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t in_window = 0;
    for (int i = 0; i < count; i += 1) {
        if (dom_in_harmony_window(&tracks[i])) {
            in_window += 1;
        }
    }
    return (in_window * 10000) / (int64_t)count;
}

void met_print_row(const Track *track) {
    printf("ROW id=%s instrument=%s tempo=%" PRId64 " bars=%" PRId64
           " level=%" PRId64 " score=%" PRId64 "\n",
           track->id, track->instrument, track->tempo, track->bars,
           track->level, dom_track_score(track));
}

void met_print_track(const Track *track) {
    printf("TRACK id=%s member=%s instrument=%s tempo=%" PRId64 " bars=%" PRId64
           " level=%" PRId64 " score=%" PRId64 "\n",
           track->id, track->member, track->instrument, track->tempo,
           track->bars, track->level, dom_track_score(track));
}

void met_print_rank(int rank, const Track *track) {
    printf("RANK %d %s score=%" PRId64 "\n", rank, track->id, dom_track_score(track));
}

void met_print_report(const Registry *registry, const JournalLog *journal) {
    const int count = registry->count;
    const int64_t mean = met_mean_score(registry->tracks, count);
    printf("REPORT count=%d mean=%" PRId64 " median_bars=%" PRId64
           " p90_tempo=%" PRId64 " outliers=%" PRId64 " harmony=%" PRId64
           " instruments=%d journal=%d revisions=%" PRId64 "\n",
           count, mean,
           met_median_bars(registry->tracks, count),
           met_p90_tempo(registry->tracks, count),
           met_outlier_count(registry->tracks, count, mean),
           met_harmony_bps(registry->tracks, count),
           reg_distinct_instruments(registry),
           jrn_depth(journal),
           jrn_revisions(journal));
}
