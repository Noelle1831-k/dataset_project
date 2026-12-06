#include "app.h"

int segment_cmp(const void *left, const void *right) {
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->end != b->end) {
        return a->end < b->end ? -1 : 1;
    }
    if (a->sid != b->sid) {
        return a->sid < b->sid ? -1 : 1;
    }
    return 0;
}

void sort_segments(Segment *segs, int count) {
    if (count > 1) {
        qsort(segs, (size_t)count, sizeof(Segment), segment_cmp);
    }
}

void format_segment(const Segment *seg, char *out, size_t cap) {
    long long dur = (long long)seg->end - (long long)seg->start;
    snprintf(out, cap, "SEG %d %s %s %d %d %d %lld", seg->sid, seg->action, seg->obj,
             seg->count, seg->start, seg->end, dur);
}

void handle_list(Store *st, const Tokens *tokens) {
    Video *video = NULL;
    Segment *copy = NULL;
    char line[256];
    int i = 0;
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_name(tokens->items[1])) {
        printf("ERR ARGS\n");
        return;
    }
    video = store_find(st, tokens->items[1]);
    if (video == NULL) {
        printf("ERR NO_VID\n");
        return;
    }
    if (video->seg_count > 0) {
        copy = (Segment *)malloc((size_t)video->seg_count * sizeof(Segment));
        if (copy == NULL) {
            printf("ERR ARGS\n");
            return;
        }
        while (i < video->seg_count) {
            copy[i] = video->segs[i];
            i += 1;
        }
    }
    sort_segments(copy, video->seg_count);
    i = 0;
    while (i < video->seg_count) {
        format_segment(&copy[i], line, sizeof(line));
        printf("%s\n", line);
        i += 1;
    }
    printf("END %d\n", video->seg_count);
    if (copy != NULL) {
        free(copy);
    }
}
