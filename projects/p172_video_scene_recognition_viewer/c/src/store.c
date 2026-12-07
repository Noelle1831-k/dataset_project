#include "app.h"

static int compare_frames(const void *left, const void *right) {
    const Frame *a = (const Frame *)left;
    const Frame *b = (const Frame *)right;
    if (a->ts < b->ts) {
        return -1;
    }
    if (a->ts > b->ts) {
        return 1;
    }
    return 0;
}

int hue_distance(int a, int b) {
    int diff = a - b;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff > 180) {
        diff = 360 - diff;
    }
    return diff;
}

Video *find_video(Store *store, const char *ident) {
    for (int i = 0; i < store->video_count; ++i) {
        if (strcmp(store->videos[i].ident, ident) == 0) {
            return &store->videos[i];
        }
    }
    return NULL;
}

Frame *find_frame(Video *video, int ts) {
    for (int i = 0; i < video->frame_count; ++i) {
        if (video->frames[i].ts == ts) {
            return &video->frames[i];
        }
    }
    return NULL;
}

void take_snapshot(const Store *store, Snapshot *snap) {
    snap->video_count = store->video_count;
    for (int i = 0; i < store->video_count; ++i) {
        snap->videos[i] = store->videos[i];
    }
}

void restore_snapshot(Store *store, const Snapshot *snap) {
    store->video_count = snap->video_count;
    for (int i = 0; i < snap->video_count; ++i) {
        store->videos[i] = snap->videos[i];
    }
}

int build_scenes(const Video *video, Scene *out, int capacity) {
    if (video->frame_count == 0) {
        return 0;
    }
    Frame sorted[MAX_FRAMES];
    memcpy(sorted, video->frames, (size_t)video->frame_count * sizeof(Frame));
    qsort(sorted, (size_t)video->frame_count, sizeof(Frame), compare_frames);
    int starts[MAX_FRAMES];
    int start_count = 0;
    starts[start_count] = 0;
    start_count += 1;
    for (int i = 1; i < video->frame_count; ++i) {
        const Frame *frame = &sorted[i];
        const Frame *prev = &sorted[i - 1];
        int bright_change = abs(frame->brightness - prev->brightness) >= BRIGHT_DELTA;
        bool changed = bright_change || frame->motion >= MOTION_SPIKE;
        changed = changed || hue_distance(frame->hue, prev->hue) >= HUE_DELTA;
        if (changed) {
            starts[start_count] = i;
            start_count += 1;
        }
    }
    int made = 0;
    for (int pos = 0; pos < start_count && made < capacity; ++pos) {
        int begin_index = starts[pos];
        int end_index = video->frame_count - 1;
        if (pos + 1 < start_count) {
            end_index = starts[pos + 1] - 1;
        }
        int begin = sorted[begin_index].ts;
        int finish = video->duration - 1;
        if (pos + 1 < start_count) {
            finish = sorted[starts[pos + 1]].ts - 1;
        }
        int total_bright = 0;
        int total_hue = 0;
        int peak = 0;
        int count = end_index - begin_index + 1;
        for (int i = begin_index; i <= end_index; ++i) {
            total_bright += sorted[i].brightness;
            total_hue += sorted[i].hue;
            if (sorted[i].motion > peak) {
                peak = sorted[i].motion;
            }
        }
        Scene *scene = &out[made];
        scene->start = begin;
        scene->end = finish;
        scene->count = count;
        scene->avg_brightness = total_bright / count;
        scene->peak_motion = peak;
        scene->avg_hue = total_hue / count;
        made += 1;
    }
    return made;
}
