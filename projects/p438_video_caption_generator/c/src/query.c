/* LIST filtering, range scans and deterministic row formatting. */

#include "app.h"

int matches(const Video *video, const char *selector, long long minimum) {
    if (strcmp(selector, "*") != 0 && strcmp(video->lang, selector) != 0) {
        return 0;
    }
    if (video->score < minimum) {
        return 0;
    }
    return 1;
}

int segment_window(const Video *video, long long lo, long long hi) {
    int total = 0;
    int idx = 0;
    while (idx < video->seg_count) {
        const Segment *seg = &video->segs[idx];
        if (seg->start >= lo && seg->end <= hi) {
            total += 1;
        }
        idx += 1;
    }
    return total;
}

void print_video(const Video *video) {
    int flag = video->generated ? 1 : 0;
    printf("VID %s %s %lld %d %d %lld\n", video->vid, video->lang, video->dur,
           video->seg_count, flag, video->score);
}

int handle_list(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 2) {
        printf("ERR ARG\n");
        return 0;
    }
    char selector[LANG_MAX + 2];
    if (!parse_selector(args[0], selector)) {
        printf("ERR ARG\n");
        return 0;
    }
    long long minimum = 0;
    if (!parse_int(args[1], &minimum)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (minimum < BASE_MIN || minimum > BASE_MAX) {
        printf("ERR ARG\n");
        return 0;
    }
    int found = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (matches(&store->videos[i], selector, minimum)) {
            found += 1;
        }
    }
    printf("OK LIST %d\n", found);
    for (int i = 0; i < store->count; i += 1) {
        if (matches(&store->videos[i], selector, minimum)) {
            print_video(&store->videos[i]);
        }
    }
    return 1;
}
