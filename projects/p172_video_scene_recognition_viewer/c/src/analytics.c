#include "app.h"

static int compare_ints(const void *left, const void *right) {
    const int *a = (const int *)left;
    const int *b = (const int *)right;
    return a[0] - b[0];
}

int median_int(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_ints);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static void print_summary(Store *store, const char *label, Video *only) {
    int video_total = only == NULL ? store->video_count : 1;
    int frames = 0;
    int scenes_total = 0;
    int bright_total = 0;
    int peak = 0;
    int duration = 0;
    int spans[MAX_VIDEOS * MAX_FRAMES];
    int span_count = 0;
    for (int v = 0; v < store->video_count; ++v) {
        Video *video = &store->videos[v];
        if (only != NULL && video != only) {
            continue;
        }
        frames += video->frame_count;
        duration += video->duration;
        Scene scenes[MAX_FRAMES];
        int scene_count = build_scenes(video, scenes, MAX_FRAMES);
        scenes_total += scene_count;
        for (int i = 0; i < video->frame_count; ++i) {
            bright_total += video->frames[i].brightness;
            if (video->frames[i].motion > peak) {
                peak = video->frames[i].motion;
            }
        }
        for (int i = 0; i < scene_count; ++i) {
            spans[span_count] = scenes[i].end - scenes[i].start + 1;
            span_count += 1;
        }
    }
    if (frames == 0) {
        emit_error("NOFRAMES");
        return;
    }
    int span_total = 0;
    for (int i = 0; i < span_count; ++i) {
        span_total += spans[i];
    }
    int mean_span = span_total / span_count;
    int median_span = median_int(spans, span_count);
    printf("STATS %s %d %d %d %d %d %d %d %d\n", label, video_total, frames,
        scenes_total, duration, bright_total / frames, peak, mean_span, median_span);
}

void handle_stats(Store *store, char **args, int argc) {
    if (argc != 1) {
        emit_error("SYNTAX");
        return;
    }
    if (equals_ci(args[0], "ALL")) {
        print_summary(store, "ALL", NULL);
        return;
    }
    Video *video = find_video(store, args[0]);
    if (video == NULL) {
        emit_error("NOTFOUND");
        return;
    }
    print_summary(store, video->ident, video);
}
