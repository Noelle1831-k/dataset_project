#include "app.h"

int key_value(const Frame *frame, const char *sortkey) {
    if (strcmp(sortkey, "x") == 0) {
        return frame->x;
    }
    if (strcmp(sortkey, "y") == 0) {
        return frame->y;
    }
    if (strcmp(sortkey, "area") == 0) {
        return frame_area(frame);
    }
    if (strcmp(sortkey, "border") == 0) {
        return frame->border;
    }
    return frame->id;
}

static int compare_frames(const Frame *a, const Frame *b, const char *sortkey) {
    int ka = key_value(a, sortkey);
    int kb = key_value(b, sortkey);
    if (ka < kb) {
        return -1;
    }
    if (ka > kb) {
        return 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void sort_frames(const Frame *in, int n, const char *key, Frame *out) {
    for (int i = 0; i < n; i += 1) {
        out[i] = in[i];
    }
    for (int i = 1; i < n; i += 1) {
        Frame cur = out[i];
        int j = i - 1;
        while (j >= 0) {
            if (compare_frames(&out[j], &cur, key) <= 0) {
                break;
            }
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = cur;
    }
}

int rank_position(const Frame *frames, int n, int fid, const char *key) {
    Frame *ordered = NULL;
    int pos = 0;
    if (n > 0) {
        ordered = (Frame *)malloc(sizeof(Frame) * (size_t)n);
        if (ordered == NULL) {
            return 0;
        }
        sort_frames(frames, n, key, ordered);
    }
    for (int i = 0; i < n; i += 1) {
        pos += 1;
        if (ordered[i].id == fid) {
            free(ordered);
            return pos;
        }
    }
    free(ordered);
    return 0;
}
