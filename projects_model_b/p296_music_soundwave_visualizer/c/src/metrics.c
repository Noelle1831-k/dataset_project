#include "common.h"

static int compare_i64(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

Visual met_view(const Track *track) {
    Visual row;
    dom_visual(track, &row);
    return row;
}

i64 met_mean(const i64 *values, size_t count) {
    if (count == 0) return 0;
    i64 total = 0;
    for (size_t index = 0; index < count; ++index) total += values[index];
    return total / (i64)count;
}

i64 met_median(const i64 *values, size_t count) {
    if (count == 0) return 0;
    i64 *ordered = (i64 *)malloc(count * sizeof(i64));
    if (ordered == NULL) return 0;
    memcpy(ordered, values, count * sizeof(i64));
    qsort(ordered, count, sizeof(i64), compare_i64);
    size_t middle = count / 2;
    i64 result;
    if (count % 2 == 1) result = ordered[middle];
    else result = (ordered[middle - 1] + ordered[middle]) / 2;
    free(ordered);
    return result;
}

i64 met_percentile(const i64 *values, size_t count, i64 percent) {
    if (count == 0) return 0;
    i64 *ordered = (i64 *)malloc(count * sizeof(i64));
    if (ordered == NULL) return 0;
    memcpy(ordered, values, count * sizeof(i64));
    qsort(ordered, count, sizeof(i64), compare_i64);
    i64 index = ((i64)count * percent + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= (i64)count) index = (i64)count - 1;
    i64 result = ordered[(size_t)index];
    free(ordered);
    return result;
}

void met_format_row(const Visual *row, char *out, size_t out_size) {
    snprintf(out, out_size,
             "ROW id=%s score=%" PRId64 " peak=%" PRId64
             " energy=%" PRId64 " complexity=%" PRId64 " band=%s",
             row->id, row->score, row->peak, row->energy, row->complexity,
             row->band);
}

void met_format_track(const Visual *row, char *out, size_t out_size) {
    snprintf(out, out_size,
             "TRACK id=%s bpm=%" PRId64 " duration=%" PRId64
             " style=%s color=%s zoom=%" PRId64 " score=%" PRId64
             " peak=%" PRId64 " energy=%" PRId64 " complexity=%" PRId64
             " band=%s low=%" PRId64 " mid=%" PRId64 " high=%" PRId64,
             row->id, row->bpm, row->duration, row->style, row->color,
             row->zoom, row->score, row->peak, row->energy, row->complexity,
             row->band, row->low, row->mid, row->high);
}

void met_write_aggregate(const Registry *reg) {
    size_t count = 0;
    Track *tracks = reg_sorted_alloc(reg, &count);
    if (tracks == NULL) return;
    i64 *scores = (i64 *)malloc(count * sizeof(i64));
    i64 *peaks = (i64 *)malloc(count * sizeof(i64));
    if (scores == NULL || peaks == NULL) {
        free(scores);
        free(peaks);
        free(tracks);
        return;
    }
    i64 energy_total = 0;
    i64 complexity_max = 0;
    i64 focus_low = 0;
    i64 focus_mid = 0;
    i64 focus_high = 0;
    for (size_t index = 0; index < count; ++index) {
        Visual row = met_view(&tracks[index]);
        scores[index] = row.score;
        peaks[index] = row.peak;
        energy_total += row.energy;
        if (row.complexity > complexity_max) complexity_max = row.complexity;
        if (strcmp(row.band, "low") == 0) ++focus_low;
        else if (strcmp(row.band, "mid") == 0) ++focus_mid;
        else ++focus_high;
    }
    printf("REPORT tracks=%zu score_mean=%" PRId64
           " score_median=%" PRId64 " score_p90=%" PRId64
           " peak_mean=%" PRId64 " energy_total=%" PRId64
           " complexity_max=%" PRId64 " focus_low=%" PRId64
           " focus_mid=%" PRId64 " focus_high=%" PRId64 "\n",
           count, met_mean(scores, count), met_median(scores, count),
           met_percentile(scores, count, 90), met_mean(peaks, count),
           energy_total, complexity_max, focus_low, focus_mid, focus_high);
    static const char *style_names[4] = {"bar", "particle", "radial", "wave"};
    static const char *color_names[5] = {
        "amber", "cyan", "ice", "lime", "magenta"};
    printf("STYLE ");
    for (int style = 0; style < 4; ++style) {
        i64 amount = 0;
        for (size_t index = 0; index < count; ++index) {
            if (strcmp(tracks[index].style, style_names[style]) == 0) ++amount;
        }
        printf("%s%s=%" PRId64, style == 0 ? "" : " ", style_names[style], amount);
    }
    printf("\nCOLOR ");
    for (int color = 0; color < 5; ++color) {
        i64 amount = 0;
        for (size_t index = 0; index < count; ++index) {
            if (strcmp(tracks[index].color, color_names[color]) == 0) ++amount;
        }
        printf("%s%s=%" PRId64, color == 0 ? "" : " ", color_names[color], amount);
    }
    printf("\n");
    free(scores);
    free(peaks);
    free(tracks);
}
