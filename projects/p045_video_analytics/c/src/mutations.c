#include "app.h"

static void err(const char *code) {
    printf("%s\n", code);
}

static void do_addvid(Store *st, const Tokens *tokens) {
    long long duration = 0;
    const char *kind = NULL;
    if (tokens->count != 5) {
        err("ERR ARGS");
        return;
    }
    kind = parse_kind(tokens->items[3]);
    if (!valid_name(tokens->items[1]) || !valid_name(tokens->items[2])) {
        err("ERR ARGS");
        return;
    }
    if (kind == NULL || !parse_range(tokens->items[4], 1, 86400000, &duration)) {
        err("ERR ARGS");
        return;
    }
    if (store_exists(st, tokens->items[1])) {
        err("ERR DUP_VID");
        return;
    }
    Video video;
    make_video(&video, tokens->items[1], tokens->items[2], kind, duration);
    store_insert(st, &video);
    video_free(&video);
    record_mutation(st, "ADDVID", tokens->items[1], 0, NULL);
    printf("OK ADDVID %s\n", tokens->items[1]);
}

static void do_addseg(Store *st, const Tokens *tokens) {
    long long count = 0;
    long long start = 0;
    long long end = 0;
    int numbers_ok = 0;
    Video *video = NULL;
    Video snapshot;
    Segment seg;
    int sid = 0;
    if (tokens->count != 7) {
        err("ERR ARGS");
        return;
    }
    numbers_ok = parse_range(tokens->items[4], 1, 1000, &count);
    if (!parse_range(tokens->items[5], 0, 86400000, &start)) {
        numbers_ok = 0;
    }
    if (!parse_range(tokens->items[6], 0, 86400000, &end)) {
        numbers_ok = 0;
    }
    if (!valid_name(tokens->items[1]) || !valid_name(tokens->items[2]) || !valid_name(tokens->items[3])) {
        err("ERR ARGS");
        return;
    }
    if (!numbers_ok) {
        err("ERR ARGS");
        return;
    }
    video = store_find(st, tokens->items[1]);
    if (video == NULL) {
        err("ERR NO_VID");
        return;
    }
    if (start >= end || end > video->duration) {
        err("ERR RANGE");
        return;
    }
    clone_video(video, &snapshot);
    sid = st->next_sid;
    st->next_sid = st->next_sid + 1;
    seg.sid = sid;
    strncpy(seg.action, tokens->items[2], NAME_LEN - 1);
    seg.action[NAME_LEN - 1] = '\0';
    strncpy(seg.obj, tokens->items[3], NAME_LEN - 1);
    seg.obj[NAME_LEN - 1] = '\0';
    seg.count = (int)count;
    seg.start = (int)start;
    seg.end = (int)end;
    video_push_seg(video, &seg);
    record_mutation(st, "ADDSEG", tokens->items[1], 1, &snapshot);
    video_free(&snapshot);
    printf("OK SEG %d\n", sid);
}

static void do_move(Store *st, const Tokens *tokens) {
    long long dx = 0;
    long long dy = 0;
    int numbers_ok = 0;
    Video *video = NULL;
    Video snapshot;
    if (tokens->count != 4) {
        err("ERR ARGS");
        return;
    }
    numbers_ok = parse_range(tokens->items[2], -100000, 100000, &dx);
    if (!parse_range(tokens->items[3], -100000, 100000, &dy)) {
        numbers_ok = 0;
    }
    if (!valid_name(tokens->items[1])) {
        err("ERR ARGS");
        return;
    }
    if (!numbers_ok) {
        err("ERR ARGS");
        return;
    }
    video = store_find(st, tokens->items[1]);
    if (video == NULL) {
        err("ERR NO_VID");
        return;
    }
    clone_video(video, &snapshot);
    long long step = (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
    video->path = video->path + step;
    video->posx = video->posx + dx;
    video->posy = video->posy + dy;
    video->moves = video->moves + 1;
    record_mutation(st, "MOVE", tokens->items[1], 1, &snapshot);
    video_free(&snapshot);
    printf("OK MOVE %s %lld %lld %lld\n", tokens->items[1], video->path, video->posx, video->posy);
}

static void do_delvid(Store *st, const Tokens *tokens) {
    Video *video = NULL;
    Video snapshot;
    int removed = 0;
    if (tokens->count != 2) {
        err("ERR ARGS");
        return;
    }
    if (!valid_name(tokens->items[1])) {
        err("ERR ARGS");
        return;
    }
    video = store_find(st, tokens->items[1]);
    if (video == NULL) {
        err("ERR NO_VID");
        return;
    }
    clone_video(video, &snapshot);
    removed = segment_count(video);
    store_remove(st, tokens->items[1]);
    record_mutation(st, "DELVID", tokens->items[1], 1, &snapshot);
    video_free(&snapshot);
    printf("OK DEL %s %d\n", tokens->items[1], removed);
}

static void do_undo(Store *st, const Tokens *tokens) {
    long long n = 0;
    long long applied = 0;
    if (tokens->count != 2) {
        err("ERR ARGS");
        return;
    }
    if (!parse_range(tokens->items[1], 1, 100000, &n)) {
        err("ERR ARGS");
        return;
    }
    applied = apply_undo(st, n);
    printf("OK UNDO %lld\n", applied);
}

int dispatch_mutation(Store *st, const Tokens *tokens) {
    const char *command = tokens->items[0];
    if (strcmp(command, "ADDVID") == 0) {
        do_addvid(st, tokens);
        return 1;
    }
    if (strcmp(command, "ADDSEG") == 0) {
        do_addseg(st, tokens);
        return 1;
    }
    if (strcmp(command, "MOVE") == 0) {
        do_move(st, tokens);
        return 1;
    }
    if (strcmp(command, "DELVID") == 0) {
        do_delvid(st, tokens);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        do_undo(st, tokens);
        return 1;
    }
    return 0;
}
