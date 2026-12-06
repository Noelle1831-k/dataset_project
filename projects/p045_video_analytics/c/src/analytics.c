#include "app.h"

long long integer_mean(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

long long lower_median(const long long *durations, int count) {
    long long *copy = NULL;
    long long result = 0;
    int i = 0;
    int j = 0;
    if (count <= 0) {
        return 0;
    }
    copy = (long long *)malloc((size_t)count * sizeof(long long));
    if (copy == NULL) {
        return 0;
    }
    while (i < count) {
        copy[i] = durations[i];
        i += 1;
    }
    i = 1;
    while (i < count) {
        long long key = copy[i];
        j = i - 1;
        while (j >= 0 && copy[j] > key) {
            copy[j + 1] = copy[j];
            j -= 1;
        }
        copy[j + 1] = key;
        i += 1;
    }
    result = copy[(count - 1) / 2];
    free(copy);
    return result;
}

void summarize(Video **videos, int count, long long *out) {
    long long segs = 0;
    long long objects = 0;
    long long total_dur = 0;
    long long max_count = 0;
    long long *durations = NULL;
    int duration_count = 0;
    int i = 0;
    int j = 0;
    i = 0;
    while (i < count) {
        duration_count += videos[i]->seg_count;
        i += 1;
    }
    if (duration_count > 0) {
        durations = (long long *)malloc((size_t)duration_count * sizeof(long long));
    }
    i = 0;
    while (i < count) {
        j = 0;
        while (j < videos[i]->seg_count) {
            const Segment *seg = &videos[i]->segs[j];
            long long span = (long long)seg->end - (long long)seg->start;
            segs += 1;
            objects += seg->count;
            total_dur += span;
            if (seg->count > max_count) {
                max_count = seg->count;
            }
            if (durations != NULL) {
                durations[segs - 1] = span;
            }
            j += 1;
        }
        i += 1;
    }
    out[0] = count;
    out[1] = segs;
    out[2] = objects;
    out[3] = integer_mean(total_dur, segs);
    out[4] = lower_median(durations, (int)segs);
    out[5] = max_count;
    if (durations != NULL) {
        free(durations);
    }
}

void handle_stats(Store *st, const Tokens *tokens) {
    const char *scope = NULL;
    Video **videos = NULL;
    int count = 0;
    long long values[6];
    int i = 0;
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    scope = parse_scope(tokens->items[1]);
    if (scope == NULL) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(scope, "ALL") == 0) {
        if (st->count > 0) {
            videos = (Video **)malloc((size_t)st->count * sizeof(Video *));
        }
        while (i < st->count) {
            videos[count] = st->videos[i];
            count += 1;
            i += 1;
        }
    } else {
        Video *video = store_find(st, tokens->items[1]);
        if (video == NULL) {
            printf("ERR NO_VID\n");
            return;
        }
        videos = (Video **)malloc(sizeof(Video *));
        if (videos == NULL) {
            printf("ERR ARGS\n");
            return;
        }
        videos[0] = video;
        count = 1;
    }
    summarize(videos, count, values);
    printf("STATS %lld %lld %lld %lld %lld %lld\n", values[0], values[1], values[2],
           values[3], values[4], values[5]);
    if (videos != NULL) {
        free(videos);
    }
}
