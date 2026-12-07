#include "app.h"

typedef struct {
    int score;
    Segment seg;
} Ranked;

int word_count(const char *text) {
    int count = 0;
    const char *p = text;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        count += 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
    }
    return count;
}

int segment_score(const Segment *seg) {
    return (seg->end - seg->start) * (word_count(seg->text) + 1);
}

void handle_rank(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[8];
    char vid[MAX_NAME + 1];
    Segment segs[MAX_SEGS];
    Ranked ranked[MAX_SEGS];
    Video *video = NULL;
    int count = 0;
    int limit = 0;
    int index = 0;
    int spot = 0;
    int take = 0;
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
    if (!parse_int(parts[1], &limit) || limit < 1) {
        printf("ERR ARGS\n");
        return;
    }
    count = sorted_segments(video, segs, MAX_SEGS);
    for (index = 0; index < count; index += 1) {
        Ranked key;
        key.score = segment_score(&segs[index]);
        key.seg = segs[index];
        spot = index;
        while (spot > 0) {
            Ranked *prev = &ranked[spot - 1];
            if (prev->score < key.score ||
                (prev->score == key.score && prev->seg.start > key.seg.start) ||
                (prev->score == key.score && prev->seg.start == key.seg.start &&
                 prev->seg.sid > key.seg.sid)) {
                ranked[spot] = *prev;
                spot -= 1;
            } else {
                break;
            }
        }
        ranked[spot] = key;
    }
    take = limit;
    if (take > count) {
        take = count;
    }
    printf("OK RANK %d\n", take);
    for (index = 0; index < take; index += 1) {
        printf("TOP %d %d %d\n", index + 1, ranked[index].seg.sid, ranked[index].score);
    }
}
