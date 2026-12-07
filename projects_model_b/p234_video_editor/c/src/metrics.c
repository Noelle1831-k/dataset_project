#include "common.h"

typedef struct {
    int64_t left;
    int64_t right;
} Interval;

typedef struct {
    char asset[ID_MAX];
    int64_t ms;
    int64_t uses;
} RankRow;

static void met_sort_i64(int64_t *values, int count) {
    for (int i = 1; i < count; i++) {
        int64_t value = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > value) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = value;
    }
}

static int64_t met_occupied(const Clip *clips[], int count) {
    Interval spans[MAX_CLIPS];
    for (int i = 0; i < count; i++) {
        spans[i].left = clips[i]->start;
        spans[i].right = clips[i]->start + clip_duration(clips[i]);
    }
    for (int i = 1; i < count; i++) {
        Interval value = spans[i];
        int j = i - 1;
        while (j >= 0 && (spans[j].left > value.left ||
               (spans[j].left == value.left && spans[j].right > value.right))) {
            spans[j + 1] = spans[j];
            j--;
        }
        spans[j + 1] = value;
    }
    int64_t occupied = 0;
    if (count > 0) {
        int64_t start = spans[0].left;
        int64_t end = spans[0].right;
        for (int i = 1; i < count; i++) {
            if (spans[i].left <= end) {
                if (spans[i].right > end) end = spans[i].right;
            } else {
                occupied += end - start;
                start = spans[i].left;
                end = spans[i].right;
            }
        }
        occupied += end - start;
    }
    return occupied;
}

static void met_rank_sort(RankRow *rows, int count) {
    for (int i = 1; i < count; i++) {
        RankRow value = rows[i];
        int j = i - 1;
        while (j >= 0 && (rows[j].ms < value.ms ||
               (rows[j].ms == value.ms && strcmp(rows[j].asset, value.asset) > 0))) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = value;
    }
}

StatusCode met_report(const Registry *registry, char tokens[][TOKEN_MAX], int ntok) {
    static const char *REPORT_KEYS[] = {"top"};
    StatusCode status = lex_validate_kv(tokens, ntok, REPORT_KEYS, 1, NULL, 0);
    if (status != ST_OK) return status;
    int64_t top = 3;
    status = lex_int_key(tokens, ntok, "top", false, 3, 0, 5, &top);
    if (status != ST_OK) return status;
    const Clip *clips[MAX_CLIPS];
    int count = 0;
    int64_t total = 0;
    int64_t gain = 0;
    int effects = 0;
    int64_t durations[MAX_CLIPS];
    RankRow rows[MAX_ASSETS];
    int row_count = 0;
    for (int i = 0; i < registry->clip_count; i++) {
        const Clip *clip = &registry->clips[i];
        clips[count] = clip;
        durations[count] = clip_duration(clip);
        count++;
        total += clip_duration(clip);
        gain += clip->gain;
        if (strcmp(clip->effect, "none") != 0) effects++;
        int found = -1;
        for (int r = 0; r < row_count; r++) {
            if (strcmp(rows[r].asset, clip->asset) == 0) {
                found = r;
                break;
            }
        }
        if (found < 0) {
            found = row_count++;
            snprintf(rows[found].asset, ID_MAX, "%s", clip->asset);
            rows[found].ms = 0;
            rows[found].uses = 0;
        }
        rows[found].ms += clip_duration(clip);
        rows[found].uses++;
    }
    int64_t occupied = met_occupied(clips, count);
    int64_t mean = count > 0 ? total / count : 0;
    int64_t median = 0;
    int64_t p95 = 0;
    if (count > 0) {
        met_sort_i64(durations, count);
        if (count % 2 == 1) {
            median = durations[count / 2];
        } else {
            median = (durations[count / 2 - 1] + durations[count / 2]) / 2;
        }
        p95 = durations[(count - 1) * 95 / 100];
    }
    int64_t density = total > 0 ? occupied * 10000 / total : 0;
    printf("OK REPORT assets=%d clips=%d total_ms=%" PRId64
           " occupied_ms=%" PRId64 " overlap_ms=%" PRId64
           " mean_ms=%" PRId64 " median_ms=%" PRId64 " p95_ms=%" PRId64
           " effects=%d gain_bp=%" PRId64 " density_bp=%" PRId64 "\n",
           registry->asset_count, count, total, occupied, total - occupied,
           mean, median, p95, effects, gain, density);
    met_rank_sort(rows, row_count);
    int shown = row_count < (int)top ? row_count : (int)top;
    for (int i = 0; i < shown; i++) {
        printf("TOP rank=%d asset=%s ms=%" PRId64 " clips=%" PRId64 "\n",
               i + 1, rows[i].asset, rows[i].ms, rows[i].uses);
    }
    return ST_OK;
}
