#include "app.h"

long long track_motion(const Track *track) {
    long long total = 0;
    int i = 0;
    while (i + 1 < track->key_count) {
        const Keyframe *first = &track->frames[i];
        const Keyframe *second = &track->frames[i + 1];
        long long dx = second->x - first->x;
        long long dy = second->y - first->y;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        total += dx + dy;
        i++;
    }
    return total;
}

long long median_value(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static int compare_ll(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void cmd_stats(Store *store, char **args, int argc) {
    long long keys = 0;
    long long motion = 0;
    long long low_frame = -1;
    long long high_frame = -1;
    long long mean = 0;
    long long span = 0;
    long long motions[MAX_TRACKS];
    int motion_count = 0;
    int i = 0;
    (void)args;
    if (argc != 0) {
        printf("ERR ARG\n");
        return;
    }
    for (i = 0; i < store->count; i++) {
        const Track *track = &store->tracks[i];
        long long value = track_motion(track);
        keys += (long long)track->key_count;
        motion += value;
        motions[motion_count] = value;
        motion_count++;
        if (track->key_count > 0) {
            long long first_frame = track->frames[0].frame;
            long long last_frame = track->frames[track->key_count - 1].frame;
            if (low_frame < 0 || first_frame < low_frame) {
                low_frame = first_frame;
            }
            if (high_frame < 0 || last_frame > high_frame) {
                high_frame = last_frame;
            }
        }
    }
    if (store->count > 0) {
        mean = keys / (long long)store->count;
    }
    if (low_frame >= 0) {
        span = high_frame - low_frame;
    }
    qsort(motions, (size_t)motion_count, sizeof(long long), compare_ll);
    printf("STATS tracks=%d keys=%lld motion=%lld mean=%lld median=%lld span=%lld\n",
           store->count, keys, motion, mean, median_value(motions, motion_count), span);
}
