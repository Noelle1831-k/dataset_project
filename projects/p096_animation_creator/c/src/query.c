#include "app.h"

bool sample_segment(const Keyframe *first, const Keyframe *second, long long frame,
                    long long *out_x, long long *out_y) {
    long long num = frame - first->frame;
    long long den = second->frame - first->frame;
    long long pnum = 0;
    long long pden = 0;
    long long dx = 0;
    long long dy = 0;
    if (first->ease == 0) {
        pnum = num;
        pden = den;
    } else if (first->ease == 1) {
        pnum = num * num;
        pden = den * den;
    } else {
        pnum = den * den - (den - num) * (den - num);
        pden = den * den;
    }
    dx = second->x - first->x;
    dy = second->y - first->y;
    *out_x = first->x + trunc_div(dx * pnum, pden);
    *out_y = first->y + trunc_div(dy * pnum, pden);
    return true;
}

bool interpolate(const Track *track, long long frame, long long *out_x, long long *out_y) {
    int i = 0;
    const Keyframe *last = NULL;
    if (track->key_count == 0) {
        return false;
    }
    last = &track->frames[track->key_count - 1];
    if (frame <= track->frames[0].frame) {
        *out_x = track->frames[0].x;
        *out_y = track->frames[0].y;
        return true;
    }
    if (frame >= last->frame) {
        *out_x = last->x;
        *out_y = last->y;
        return true;
    }
    while (i + 1 < track->key_count) {
        const Keyframe *a = &track->frames[i];
        const Keyframe *b = &track->frames[i + 1];
        if (a->frame <= frame && frame < b->frame) {
            return sample_segment(a, b, frame, out_x, out_y);
        }
        i++;
    }
    *out_x = last->x;
    *out_y = last->y;
    return true;
}

void cmd_query(Store *store, char **args, int argc) {
    int id = 0;
    long long frame = 0;
    long long x = 0;
    long long y = 0;
    Track *track = NULL;
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!is_digit_token(args[0]) || !is_digit_token(args[1])) {
        printf("ERR TYPE\n");
        return;
    }
    if (!parse_id(args[0], &id)) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_frame(args[1], &frame)) {
        printf("ERR FRAME\n");
        return;
    }
    track = store_find(store, id);
    if (track == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (!interpolate(track, frame, &x, &y)) {
        printf("ERR NOKEY\n");
        return;
    }
    printf("POS %d %lld %lld %lld\n", id, frame, x, y);
}

static int list_compare(const void *left, const void *right) {
    Track *a = *(Track *const *)left;
    Track *b = *(Track *const *)right;
    int by_name = strcmp(a->name, b->name);
    if (by_name != 0) {
        return by_name;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void cmd_list(Store *store, char **args, int argc) {
    Track *picked[MAX_TRACKS];
    int picked_count = 0;
    int i = 0;
    const char *want = NULL;
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    want = args[0];
    if (strcmp(want, "-") != 0 && kind_code(want) < 0) {
        printf("ERR KIND\n");
        return;
    }
    for (i = 0; i < store->count; i++) {
        Track *track = &store->tracks[i];
        if (strcmp(want, "-") == 0 || strcmp(track->kind, want) == 0) {
            picked[picked_count] = track;
            picked_count++;
        }
    }
    qsort(picked, (size_t)picked_count, sizeof(Track *), list_compare);
    printf("LIST %s %d\n", want, picked_count);
    for (i = 0; i < picked_count; i++) {
        Track *track = picked[i];
        printf("T %d %s %s %d %lld\n", track->id, track->name, track->kind,
               track->key_count, track_motion(track));
    }
}
