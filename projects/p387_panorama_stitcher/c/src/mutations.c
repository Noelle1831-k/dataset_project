#include "app.h"

static const char *parse_frame_args(char *tokens[], int count, Frame *frame) {
    if (!count_args(count, 7)) {
        return "SYNTAX";
    }
    if (!valid_id(tokens[1])) {
        return "ARG";
    }
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int lum = 0;
    if (!parse_bounded(tokens[2], -COORD_LIMIT, COORD_LIMIT, &x)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[3], -COORD_LIMIT, COORD_LIMIT, &y)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[4], 1, 100000, &w)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[5], 1, 100000, &h)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[6], 0, LUM_LIMIT, &lum)) {
        return "ARG";
    }
    strcpy(frame->fid, tokens[1]);
    frame->x = x;
    frame->y = y;
    frame->w = w;
    frame->h = h;
    frame->lum = lum;
    return NULL;
}

const char *apply_add(Store *store, History *history, char *tokens[], int count) {
    Frame frame;
    const char *error = parse_frame_args(tokens, count, &frame);
    if (error != NULL) {
        return error;
    }
    if (store_find(store, frame.fid) != NULL) {
        return "DUP_ID";
    }
    if (store->count >= CAPACITY) {
        return "FULL";
    }
    history_begin(history);
    store_insert(store, &frame);
    history_record_add(history, frame.fid);
    return NULL;
}

const char *apply_move(Store *store, History *history, char *tokens[], int count) {
    if (!count_args(count, 4)) {
        return "SYNTAX";
    }
    if (!valid_id(tokens[1])) {
        return "ARG";
    }
    int dx = 0;
    int dy = 0;
    if (!parse_bounded(tokens[2], -COORD_LIMIT, COORD_LIMIT, &dx)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[3], -COORD_LIMIT, COORD_LIMIT, &dy)) {
        return "ARG";
    }
    Frame *frame = store_find(store, tokens[1]);
    if (frame == NULL) {
        return "NO_ID";
    }
    int next_x = frame->x + dx;
    int next_y = frame->y + dy;
    if (next_x < -COORD_LIMIT || next_x > COORD_LIMIT) {
        return "RANGE";
    }
    if (next_y < -COORD_LIMIT || next_y > COORD_LIMIT) {
        return "RANGE";
    }
    history_begin(history);
    history_record_move(history, frame->fid, frame->x, frame->y);
    frame->x = next_x;
    frame->y = next_y;
    return NULL;
}

const char *apply_expose(Store *store, History *history, char *tokens[], int count) {
    if (!count_args(count, 3)) {
        return "SYNTAX";
    }
    if (!valid_id(tokens[1])) {
        return "ARG";
    }
    int delta = 0;
    if (!parse_bounded(tokens[2], -LUM_LIMIT, LUM_LIMIT, &delta)) {
        return "ARG";
    }
    Frame *frame = store_find(store, tokens[1]);
    if (frame == NULL) {
        return "NO_ID";
    }
    int next_lum = frame->lum + delta;
    if (next_lum < 0) {
        next_lum = 0;
    } else if (next_lum > LUM_LIMIT) {
        next_lum = LUM_LIMIT;
    }
    if (next_lum != frame->lum) {
        history_begin(history);
        history_record_lum(history, frame->fid, frame->lum);
        frame->lum = next_lum;
    }
    return NULL;
}

AlignResult align_frames(Store *store, History *history, int tolerance) {
    AlignResult result = {0, 0, 0, 0};
    Frame *ordered[CAPACITY];
    int count = order_for_align(store, ordered);
    if (count == 0) {
        return result;
    }
    Frame *plan_frame[CAPACITY];
    int plan_target[CAPACITY];
    int plan_count = 0;
    int seams = 0;
    int cursor = ordered[0]->x + ordered[0]->w;
    int index = 1;
    while (index < count) {
        Frame *frame = ordered[index];
        int gap = frame->x - cursor;
        int target = frame->x;
        if (gap < 0) {
            target = cursor;
            plan_frame[plan_count] = frame;
            plan_target[plan_count] = target;
            plan_count++;
        } else if (gap > tolerance) {
            seams++;
        }
        cursor = target + frame->w;
        index++;
    }
    int total_shift = 0;
    if (plan_count > 0) {
        history_begin(history);
        int pos = 0;
        while (pos < plan_count) {
            Frame *frame = plan_frame[pos];
            int target = plan_target[pos];
            total_shift += target - frame->x;
            history_record_move(history, frame->fid, frame->x, frame->y);
            frame->x = target;
            pos++;
        }
    }
    result.shifted = plan_count;
    result.total_shift = total_shift;
    result.seams = seams;
    result.span = store_span_width(store);
    return result;
}
