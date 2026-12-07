/* Create/update/delete transitions plus the caption generation trigger. */

#include "app.h"

static int fail(const char *code) {
    printf("ERR %s\n", code);
    return 0;
}

static void sort_video_segments(Video *video) {
    for (int i = 1; i < video->seg_count; i += 1) {
        Segment key = video->segs[i];
        int j = i - 1;
        while (j >= 0) {
            Segment *prev = &video->segs[j];
            if (prev->start < key.start) {
                break;
            }
            if (prev->start == key.start && prev->end <= key.end) {
                break;
            }
            video->segs[j + 1] = video->segs[j];
            j -= 1;
        }
        video->segs[j + 1] = key;
    }
}

int handle_add(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 4) {
        return fail("SYNTAX");
    }
    if (!valid_id(args[0])) {
        return fail("ID");
    }
    if (!valid_lang(args[2])) {
        return fail("LANG");
    }
    long long dur = 0;
    if (!parse_int(args[1], &dur)) {
        return fail("SYNTAX");
    }
    if (dur < DUR_MIN || dur > DUR_MAX) {
        return fail("RANGE");
    }
    long long base = 0;
    if (!parse_int(args[3], &base)) {
        return fail("SYNTAX");
    }
    if (base < BASE_MIN || base > BASE_MAX) {
        return fail("RANGE");
    }
    if (store_has(store, args[0])) {
        return fail("DUP_ID");
    }
    if (store_at_capacity(store)) {
        return fail("CAPACITY");
    }
    Video fresh;
    memset(&fresh, 0, sizeof(fresh));
    strcpy(fresh.vid, args[0]);
    fresh.dur = dur;
    strcpy(fresh.lang, args[2]);
    fresh.base = base;
    store_put(store, &fresh);
    printf("OK ADD %s\n", fresh.vid);
    return 1;
}

int handle_seg(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs < 4) {
        return fail("SYNTAX");
    }
    Video *video = store_get(store, args[0]);
    if (video == NULL) {
        return fail("UNKNOWN_VIDEO");
    }
    if (video->generated) {
        return fail("STATE");
    }
    if (video->seg_count >= MAX_SEGMENTS) {
        return fail("CAPACITY");
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(args[1], &start) || !parse_int(args[2], &end)) {
        return fail("SYNTAX");
    }
    if (start < 0 || end > video->dur) {
        return fail("RANGE");
    }
    if (end - start < SEG_MIN_MS) {
        return fail("RANGE");
    }
    char text[TEXT_MAX + 1];
    if (!parse_words(args, 3, nargs, text)) {
        return fail("TEXT");
    }
    for (int i = 0; i < video->seg_count; i += 1) {
        Segment *seg = &video->segs[i];
        if (start < seg->end && end > seg->start) {
            return fail("OVERLAP");
        }
    }
    Segment fresh;
    fresh.start = start;
    fresh.end = end;
    strcpy(fresh.text, text);
    video->segs[video->seg_count] = fresh;
    video->seg_count += 1;
    sort_video_segments(video);
    printf("OK SEG %s %d\n", args[0], video->seg_count);
    return 1;
}

int handle_gen(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 1) {
        return fail("SYNTAX");
    }
    Video *video = store_get(store, args[0]);
    if (video == NULL) {
        return fail("UNKNOWN_VIDEO");
    }
    if (video->seg_count == 0 || video->generated) {
        return fail("STATE");
    }
    long long score = 0;
    long long lines = 0;
    build_captions(video, &score, &lines);
    video->score = score;
    video->lines = lines;
    video->generated = 1;
    printf("OK GEN %s %d %lld %lld\n", video->vid, video->seg_count, lines, score);
    for (int i = 0; i < video->seg_count; i += 1) {
        Segment *seg = &video->segs[i];
        long long budget = char_budget(seg->end - seg->start);
        char wrapped[MAX_WRAP][TEXT_MAX + 1];
        int count = wrap_words(seg->text, budget, wrapped, MAX_WRAP);
        for (int j = 0; j < count; j += 1) {
            printf("CUE %d %lld %lld %d %s\n", i + 1, seg->start, seg->end,
                   j + 1, wrapped[j]);
        }
    }
    return 1;
}

int handle_del(Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 1) {
        return fail("SYNTAX");
    }
    if (!store_has(store, args[0])) {
        return fail("UNKNOWN_VIDEO");
    }
    store_drop(store, args[0]);
    printf("OK DEL %s\n", args[0]);
    return 1;
}

int apply_mutation(Store *store, History *history, const char *cmd,
                   char args[][MAX_TOKEN], int nargs) {
    int pushed = history_push(history, store);
    int ok = 0;
    if (strcmp(cmd, "ADD") == 0) {
        ok = handle_add(store, args, nargs);
    } else if (strcmp(cmd, "SEG") == 0) {
        ok = handle_seg(store, args, nargs);
    } else if (strcmp(cmd, "GEN") == 0) {
        ok = handle_gen(store, args, nargs);
    } else {
        ok = handle_del(store, args, nargs);
    }
    if (!ok && pushed >= 0) {
        history_discard(history);
    }
    return ok;
}
