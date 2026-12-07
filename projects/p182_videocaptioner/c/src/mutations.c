#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void handle_video(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[3];
    char vid[MAX_NAME + 1];
    char title[MAX_NAME + 1];
    int duration = 0;
    strcpy(work, rest);
    if (split_head(work, 3, parts, 3) != 3) {
        fail("ARGS");
        return;
    }
    if (!parse_name(parts[0], vid) || !parse_name(parts[1], title)) {
        fail("ID");
        return;
    }
    if (!parse_duration(parts[2], &duration)) {
        fail("DUR");
        return;
    }
    if (get_video(st, vid) != NULL) {
        fail("DUP");
        return;
    }
    if (st->video_count >= MAX_VIDEOS) {
        fail("FULL");
        return;
    }
    add_video(st, vid, title, duration);
    push_video(st, vid);
    printf("OK VIDEO %s %d\n", vid, duration);
}

void handle_cap(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[4];
    char vid[MAX_NAME + 1];
    char text[MAX_TEXT + 2];
    int start = 0;
    int end = 0;
    Video *video = NULL;
    Segment seg;
    strcpy(work, rest);
    if (split_head(work, 4, parts, 4) != 4) {
        fail("ARGS");
        return;
    }
    if (!parse_name(parts[0], vid)) {
        fail("NOVID");
        return;
    }
    video = get_video(st, vid);
    if (video == NULL) {
        fail("NOVID");
        return;
    }
    if (!parse_range(parts[1], parts[2], video->duration, &start, &end)) {
        fail("RANGE");
        return;
    }
    if (!clean_text(parts[3], text)) {
        fail("TEXT");
        return;
    }
    if (st->seg_total >= MAX_SEGS) {
        fail("FULL");
        return;
    }
    memset(&seg, 0, sizeof(seg));
    seg.sid = st->next_sid;
    strcpy(seg.vid, video->vid);
    seg.start = start;
    seg.end = end;
    strcpy(seg.text, text);
    st->next_sid += 1;
    insert_segment(st, &seg);
    push_cap(st, seg.sid);
    printf("OK CAP %d %d %d\n", seg.sid, seg.start, seg.end);
}

void handle_drop(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[8];
    Segment removed;
    int sid = 0;
    strcpy(work, rest);
    if (split_tokens(work, parts, 8) != 1) {
        fail("ARGS");
        return;
    }
    if (!parse_int(parts[0], &sid) || sid <= 0) {
        fail("ARGS");
        return;
    }
    memset(&removed, 0, sizeof(removed));
    if (!remove_segment(st, sid, &removed)) {
        fail("NOSEG");
        return;
    }
    push_drop(st, &removed);
    printf("OK DROP %d\n", sid);
}

void handle_style(Store *st, const char *rest) {
    char work[MAX_LINE];
    char *parts[8];
    char vid[MAX_NAME + 1];
    char font[MAX_NAME + 1];
    char color[MAX_NAME + 1];
    int size = 0;
    Video *video = NULL;
    strcpy(work, rest);
    if (split_tokens(work, parts, 8) != 4) {
        fail("ARGS");
        return;
    }
    if (!parse_name(parts[0], vid)) {
        fail("NOVID");
        return;
    }
    video = get_video(st, vid);
    if (video == NULL) {
        fail("NOVID");
        return;
    }
    if (!parse_style_token(parts[1], font) || !parse_style_token(parts[3], color)) {
        fail("ID");
        return;
    }
    if (!parse_int(parts[2], &size) || size < MIN_SIZE || size > MAX_SIZE) {
        fail("ARGS");
        return;
    }
    push_style(st, vid, video->font, video->size, video->color);
    strcpy(video->font, font);
    video->size = size;
    strcpy(video->color, color);
    printf("OK STYLE %s %d %s\n", font, size, color);
}
