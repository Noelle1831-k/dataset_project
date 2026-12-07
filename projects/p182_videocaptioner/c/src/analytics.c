#include "app.h"

void timestamp(int ms, int comma, char *out, int cap) {
    int hours = ms / 3600000;
    int minutes = (ms % 3600000) / 60000;
    int seconds = (ms % 60000) / 1000;
    int frac = ms % 1000;
    snprintf(out, (size_t)cap, "%02d:%02d:%02d%c%03d", hours, minutes,
             seconds, comma ? ',' : '.', frac);
}

int median_of(int *values, int count) {
    int index = 0;
    int spot = 0;
    if (count <= 0) {
        return 0;
    }
    for (index = 1; index < count; index += 1) {
        int key = values[index];
        spot = index;
        while (spot > 0 && values[spot - 1] > key) {
            values[spot] = values[spot - 1];
            spot -= 1;
        }
        values[spot] = key;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int overlap_pairs(const Segment *segs, int count) {
    int starts[MAX_SEGS];
    int pairs = 0;
    int index = 0;
    int low = 0;
    for (index = 0; index < count; index += 1) {
        starts[index] = segs[index].start;
    }
    for (index = 0; index < count; index += 1) {
        int high = count;
        int reach = 0;
        int extra = 0;
        low = 0;
        while (low < high) {
            int mid = (low + high) / 2;
            if (starts[mid] < segs[index].end) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        reach = low;
        extra = reach - (index + 1);
        if (extra > 0) {
            pairs += extra;
        }
    }
    return pairs;
}

void handle_stats(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[8];
    char vid[MAX_NAME + 1];
    Segment segs[MAX_SEGS];
    int durations[MAX_SEGS];
    Video *video = NULL;
    int count = 0;
    long long total = 0;
    int coverage = 0;
    int mean = 0;
    int median = 0;
    int longest = 0;
    int best = -1;
    int pairs = 0;
    int index = 0;
    strcpy(work, rest);
    if (split_tokens(work, parts, 8) != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_name(parts[0], vid)) {
        printf("ERR NOVID\n");
        return;
    }
    video = get_video(st, vid);
    if (video == NULL) {
        printf("ERR NOVID\n");
        return;
    }
    count = sorted_segments(video, segs, MAX_SEGS);
    for (index = 0; index < count; index += 1) {
        int span = segs[index].end - segs[index].start;
        total += span;
        durations[index] = span;
    }
    if (video->duration > 0) {
        coverage = (int)((total * 10000) / video->duration);
    }
    if (count > 0) {
        mean = (int)(total / count);
    }
    median = median_of(durations, count);
    for (index = 0; index < count; index += 1) {
        int span = segs[index].end - segs[index].start;
        if (span > best) {
            best = span;
            longest = segs[index].sid;
        }
    }
    printf("OK STATS count=%d total=%lld coverage=%d mean=%d median=%d longest=%d\n",
           count, total, coverage, mean, median, longest);
    pairs = overlap_pairs(segs, count);
    if (pairs > 0) {
        printf("OVERLAP %d\n", pairs);
    }
}

void handle_export(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[8];
    char vid[MAX_NAME + 1];
    char fmt[MAX_NAME + 1];
    char start_text[32];
    char end_text[32];
    Segment segs[MAX_SEGS];
    Video *video = NULL;
    int count = 0;
    int index = 0;
    int comma = 0;
    strcpy(work, rest);
    if (split_tokens(work, parts, 8) != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_name(parts[0], vid)) {
        printf("ERR NOVID\n");
        return;
    }
    video = get_video(st, vid);
    if (video == NULL) {
        printf("ERR NOVID\n");
        return;
    }
    strcpy(fmt, parts[1]);
    for (index = 0; fmt[index] != '\0'; index += 1) {
        fmt[index] = (char)tolower((unsigned char)fmt[index]);
    }
    if (strcmp(fmt, "srt") != 0 && strcmp(fmt, "vtt") != 0) {
        printf("ERR FMT\n");
        return;
    }
    comma = strcmp(fmt, "srt") == 0;
    count = sorted_segments(video, segs, MAX_SEGS);
    printf("OK EXPORT %s %d\n", fmt, count);
    for (index = 0; index < count; index += 1) {
        timestamp(segs[index].start, comma, start_text, sizeof(start_text));
        timestamp(segs[index].end, comma, end_text, sizeof(end_text));
        printf("CUE %d %s %s %s\n", index + 1, start_text, end_text, segs[index].text);
    }
}
