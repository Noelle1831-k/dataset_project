#include "app.h"

static int fail(char *out, const char *message) {
    strcpy(out, message);
    return 0;
}

int cmd_create(Store *st, const TokenList *tokens, char *out) {
    int width = 0;
    int height = 0;
    if (tokens->n != 4) {
        return fail(out, "ERR ARG");
    }
    if (!parse_int(tokens->tok[1], &width) || !parse_int(tokens->tok[2], &height)) {
        return fail(out, "ERR ARG");
    }
    if (!in_range(width, 1, 100000) || !in_range(height, 1, 100000)) {
        return fail(out, "ERR ARG");
    }
    if (!is_name(tokens->tok[3], 16)) {
        return fail(out, "ERR BG");
    }
    reset_canvas(st, width, height, tokens->tok[3]);
    snprintf(out, 160, "OK CANVAS %d %d %s 0", width, height, tokens->tok[3]);
    return 1;
}

int cmd_frame(Store *st, const TokenList *tokens, char *out) {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int border = 0;
    if (!st->has_canvas) {
        return fail(out, "ERR NO_CANVAS");
    }
    if (tokens->n != 8) {
        return fail(out, "ERR ARG");
    }
    if (!valid_style(tokens->tok[1])) {
        return fail(out, "ERR STYLE");
    }
    if (!parse_int(tokens->tok[2], &x) || !parse_int(tokens->tok[3], &y) ||
        !parse_int(tokens->tok[4], &w) || !parse_int(tokens->tok[5], &h) ||
        !parse_int(tokens->tok[6], &border)) {
        return fail(out, "ERR ARG");
    }
    if (!valid_effect(tokens->tok[7])) {
        return fail(out, "ERR EFFECT");
    }
    if (!in_range(w, 1, 100000) || !in_range(h, 1, 100000)) {
        return fail(out, "ERR ARG");
    }
    if (!in_range(border, 0, 1000)) {
        return fail(out, "ERR ARG");
    }
    if (!in_range(x, -100000, 100000) || !in_range(y, -100000, 100000)) {
        return fail(out, "ERR ARG");
    }
    if (!fits(st, x, y, w, h)) {
        return fail(out, "ERR BOUNDS");
    }
    Frame *frame = insert_frame(st, tokens->tok[1], x, y, w, h, border, tokens->tok[7]);
    if (frame == NULL) {
        return fail(out, "ERR ARG");
    }
    push_history(st, "frame", frame->id, NULL, NULL, -1);
    snprintf(out, 160, "OK FRAME %d", frame->id);
    return 1;
}

int cmd_move(Store *st, const TokenList *tokens, char *out) {
    int fid = 0;
    int dx = 0;
    int dy = 0;
    if (tokens->n != 4) {
        return fail(out, "ERR ARG");
    }
    if (!parse_int(tokens->tok[1], &fid) || !parse_int(tokens->tok[2], &dx) ||
        !parse_int(tokens->tok[3], &dy)) {
        return fail(out, "ERR ARG");
    }
    Frame *frame = find_frame(st, fid);
    if (frame == NULL) {
        return fail(out, "ERR NOTFOUND");
    }
    Snapshot before;
    frame_snapshot(frame, &before);
    int nx = frame->x + dx;
    int ny = frame->y + dy;
    if (!fits(st, nx, ny, frame->w, frame->h)) {
        return fail(out, "ERR BOUNDS");
    }
    frame->x = nx;
    frame->y = ny;
    push_history(st, "move", fid, &before, NULL, -1);
    snprintf(out, 160, "OK MOVE %d %d %d", fid, nx, ny);
    return 1;
}

int cmd_resize(Store *st, const TokenList *tokens, char *out) {
    int fid = 0;
    int w = 0;
    int h = 0;
    if (tokens->n != 4) {
        return fail(out, "ERR ARG");
    }
    if (!parse_int(tokens->tok[1], &fid) || !parse_int(tokens->tok[2], &w) ||
        !parse_int(tokens->tok[3], &h)) {
        return fail(out, "ERR ARG");
    }
    if (!in_range(w, 1, 100000) || !in_range(h, 1, 100000)) {
        return fail(out, "ERR ARG");
    }
    Frame *frame = find_frame(st, fid);
    if (frame == NULL) {
        return fail(out, "ERR NOTFOUND");
    }
    Snapshot before;
    frame_snapshot(frame, &before);
    if (!fits(st, frame->x, frame->y, w, h)) {
        return fail(out, "ERR BOUNDS");
    }
    frame->w = w;
    frame->h = h;
    push_history(st, "resize", fid, &before, NULL, -1);
    snprintf(out, 160, "OK RESIZE %d %d %d", fid, w, h);
    return 1;
}

int cmd_effect(Store *st, const TokenList *tokens, char *out) {
    int fid = 0;
    if (tokens->n != 3) {
        return fail(out, "ERR ARG");
    }
    if (!parse_int(tokens->tok[1], &fid)) {
        return fail(out, "ERR ARG");
    }
    if (!valid_effect(tokens->tok[2])) {
        return fail(out, "ERR EFFECT");
    }
    Frame *frame = find_frame(st, fid);
    if (frame == NULL) {
        return fail(out, "ERR NOTFOUND");
    }
    Snapshot before;
    frame_snapshot(frame, &before);
    strncpy(frame->effect, tokens->tok[2], EFFECT_LEN - 1);
    frame->effect[EFFECT_LEN - 1] = '\0';
    push_history(st, "effect", fid, &before, NULL, -1);
    snprintf(out, 160, "OK EFFECT %d %s", fid, tokens->tok[2]);
    return 1;
}

int cmd_delete(Store *st, const TokenList *tokens, char *out) {
    int fid = 0;
    int idx = 0;
    if (tokens->n != 2) {
        return fail(out, "ERR ARG");
    }
    if (!parse_int(tokens->tok[1], &fid)) {
        return fail(out, "ERR ARG");
    }
    idx = index_of(st, fid);
    if (idx < 0) {
        return fail(out, "ERR NOTFOUND");
    }
    Frame removed = remove_at(st, idx);
    push_history(st, "delete", fid, NULL, &removed, idx);
    snprintf(out, 160, "OK DELETE %d", fid);
    return 1;
}
