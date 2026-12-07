#include "app.h"

static void print_clip(const Clip *clip) {
    long long duration = clip->end - clip->start;
    printf("CLIP %s %s %lld %lld %lld\n",
        clip->id, clip->source, clip->start, clip->end, duration);
}

void list_clips(Store *store, const char *min_text, const char *max_text) {
    long long low = 0;
    long long high = 0;
    if (!parse_int(min_text, &low) || !parse_int(max_text, &high)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(low, 0, MAX_MS) || !in_range(high, 0, MAX_MS)) {
        printf("ERR RANGE\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    Clip *ordered[MAX_CLIPS];
    int count = clips_in_id_order(store, ordered, MAX_CLIPS);
    int printed = 0;
    int index = 0;
    while (index < count) {
        long long duration = ordered[index]->end - ordered[index]->start;
        if (duration < low) {
            index += 1;
            continue;
        }
        if (duration > high) {
            index += 1;
            continue;
        }
        print_clip(ordered[index]);
        printed += 1;
        index += 1;
    }
    if (printed == 0) {
        printf("NONE\n");
    }
}
