#include "app.h"

typedef struct RankRow {
    int value;
    char ident[13];
} RankRow;

static int compare_rank_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->value != b->value) {
        return b->value - a->value;
    }
    return strcmp(a->ident, b->ident);
}

int video_metric(const Video *video, const char *metric) {
    if (equals_ci(metric, "frames")) {
        return video->frame_count;
    }
    if (equals_ci(metric, "duration")) {
        return video->duration;
    }
    Scene scenes[MAX_FRAMES];
    int count = build_scenes(video, scenes, MAX_FRAMES);
    if (equals_ci(metric, "scenes")) {
        return count;
    }
    int peak = 0;
    for (int i = 0; i < count; ++i) {
        if (scenes[i].peak_motion > peak) {
            peak = scenes[i].peak_motion;
        }
    }
    return peak;
}

void handle_top(Store *store, char **args, int argc) {
    if (argc != 2) {
        emit_error("SYNTAX");
        return;
    }
    long long limit = 0;
    bool limit_ok = parse_int(args[0], 1, 32, &limit);
    bool metric_ok = equals_ci(args[1], "scenes") || equals_ci(args[1], "frames")
        || equals_ci(args[1], "duration") || equals_ci(args[1], "motion");
    if (!metric_ok) {
        emit_error("METRIC");
        return;
    }
    if (!limit_ok) {
        emit_error("ARG");
        return;
    }
    RankRow rows[MAX_VIDEOS];
    int row_count = 0;
    for (int i = 0; i < store->video_count; ++i) {
        rows[row_count].value = video_metric(&store->videos[i], args[1]);
        strcpy(rows[row_count].ident, store->videos[i].ident);
        row_count += 1;
    }
    qsort(rows, (size_t)row_count, sizeof(RankRow), compare_rank_rows);
    int kept = row_count;
    if ((int)limit < kept) {
        kept = (int)limit;
    }
    printf("RANK %d\n", kept);
    for (int i = 0; i < kept; ++i) {
        printf("R %d %s %d\n", i + 1, rows[i].ident, rows[i].value);
    }
}
