#include "app.h"

int ordered_segments(Store *st, const char *vid, Segment *out, int max) {
    Video *video = get_video(st, vid);
    if (video == NULL) {
        return -1;
    }
    return sorted_segments(video, out, max);
}

void print_segments(const Segment *segs, int count) {
    int index = 0;
    for (index = 0; index < count; index += 1) {
        printf("SEG %d %d %d %s\n", segs[index].sid, segs[index].start,
               segs[index].end, segs[index].text);
    }
}

void handle_list(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[8];
    char vid[MAX_NAME + 1];
    Segment segs[MAX_SEGS];
    int count = 0;
    strcpy(work, rest);
    if (split_tokens(work, parts, 8) != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_name(parts[0], vid)) {
        printf("ERR NOVID\n");
        return;
    }
    count = ordered_segments(st, vid, segs, MAX_SEGS);
    if (count < 0) {
        printf("ERR NOVID\n");
        return;
    }
    printf("OK LIST %d\n", count);
    print_segments(segs, count);
}

void handle_find(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[2];
    char vid[MAX_NAME + 1];
    char needle[MAX_TEXT + 2];
    char lowered[MAX_TEXT + 2];
    Segment segs[MAX_SEGS];
    Segment hits[MAX_SEGS];
    int count = 0;
    int hit_count = 0;
    int index = 0;
    strcpy(work, rest);
    if (split_head(work, 2, parts, 2) != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_name(parts[0], vid)) {
        printf("ERR NOVID\n");
        return;
    }
    count = ordered_segments(st, vid, segs, MAX_SEGS);
    if (count < 0) {
        printf("ERR NOVID\n");
        return;
    }
    if (!clean_text(parts[1], needle)) {
        printf("ERR ARGS\n");
        return;
    }
    for (index = 0; needle[index] != '\0'; index += 1) {
        needle[index] = (char)tolower((unsigned char)needle[index]);
    }
    for (index = 0; index < count; index += 1) {
        size_t length = strlen(segs[index].text);
        size_t pos = 0;
        if (length > MAX_TEXT) {
            continue;
        }
        for (pos = 0; pos < length; pos += 1) {
            lowered[pos] = (char)tolower((unsigned char)segs[index].text[pos]);
        }
        lowered[length] = '\0';
        if (strstr(lowered, needle) != NULL) {
            hits[hit_count] = segs[index];
            hit_count += 1;
        }
    }
    printf("OK FIND %d\n", hit_count);
    print_segments(hits, hit_count);
}
