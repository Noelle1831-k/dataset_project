#include "common.h"

static int compare_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    return (first > second) - (first < second);
}

static void format_tenths(int64_t value, char *out, size_t cap) {
    snprintf(out, cap, "%lld.%lld", (long long)(value / 10), (long long)(value % 10));
}

void met_report(const Loop *loop, char *out, size_t cap) {
    int beats[MAX_SLOTS];
    int count = 0;
    for (int slot = 0; slot < MAX_SLOTS; ++slot) {
        if (loop->used[slot]) {
            beats[count++] = loop->chords[slot].beats;
        }
    }
    qsort(beats, (size_t)count, sizeof(int), compare_int);
    int total = 0;
    for (int index = 0; index < count; ++index) {
        total += beats[index];
    }
    int64_t mean_x10 = (int64_t)total * 10 / count;
    int64_t median_x10;
    int middle = count / 2;
    if (count % 2 == 1) {
        median_x10 = (int64_t)beats[middle] * 10;
    } else {
        median_x10 = (int64_t)(beats[middle - 1] + beats[middle]) * 5;
    }
    int rank = (9 * count + 9) / 10;
    int64_t p90_x10 = (int64_t)beats[rank - 1] * 10;
    char mean[32], median[32], p90[32], histogram[96];
    format_tenths(mean_x10, mean, sizeof(mean));
    format_tenths(median_x10, median, sizeof(median));
    format_tenths(p90_x10, p90, sizeof(p90));
    int counts[5];
    dom_quality_counts(loop, counts);
    size_t used = 0;
    for (int index = 0; index < 5; ++index) {
        used += (size_t)snprintf(histogram + used, sizeof(histogram) - used, "%s%s:%d",
                                index == 0 ? "" : ",", DOM_QUALITIES[index], counts[index]);
    }
    snprintf(out, cap,
             "REPORT id=%s tempo=%d key=%d chords=%d beats=%d mean=%s median=%s "
             "p90=%s score=%lld status=%s qualities=%s",
             loop->id, loop->tempo, loop->key, count, total, mean, median, p90,
             (long long)dom_loop_score(loop), dom_is_dense(loop) ? "dense" : "stable",
             histogram);
}

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_RANGE: return "ERR RANGE";
        default: return "";
    }
}
