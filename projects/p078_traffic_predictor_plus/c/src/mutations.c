#include "app.h"

void cmd_add(Store *s, UndoStack *u, char *tokens[], int count, char *out,
             size_t out_size) {
    if (!check_arity(count, 6)) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    const char *sid = tokens[1];
    const char *src = tokens[2];
    const char *dst = tokens[3];
    if (!valid_id(sid) || !valid_id(src) || !valid_id(dst)) {
        snprintf(out, out_size, "ERR BADID");
        return;
    }
    int length = 0;
    int capacity = 0;
    if (!parse_bounded(tokens[4], 1, 1000000, &length) ||
        !parse_bounded(tokens[5], 1, 1000000, &capacity)) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (store_has(s, sid)) {
        snprintf(out, out_size, "ERR DUP");
        return;
    }
    if (store_full(s)) {
        snprintf(out, out_size, "ERR CAP");
        return;
    }
    Segment seg;
    segment_init(&seg, sid, src, dst, length, capacity);
    if (!undo_push(u, s)) {
        snprintf(out, out_size, "ERR CAP");
        return;
    }
    store_insert(s, &seg);
    snprintf(out, out_size, "OK ADD %s", sid);
}

void cmd_obs(Store *s, UndoStack *u, char *tokens[], int count, char *out,
             size_t out_size) {
    if (!check_arity(count, 4)) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    const char *sid = tokens[1];
    if (!valid_id(sid)) {
        snprintf(out, out_size, "ERR BADID");
        return;
    }
    Segment *seg = store_get(s, sid);
    if (seg == NULL) {
        snprintf(out, out_size, "ERR NOID");
        return;
    }
    int hour = 0;
    int flow = 0;
    if (!parse_bounded(tokens[2], 0, 23, &hour) ||
        !parse_bounded(tokens[3], 0, 100000, &flow)) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (!undo_push(u, s)) {
        snprintf(out, out_size, "ERR CAP");
        return;
    }
    segment_add_observation(seg, hour, flow);
    s->obs_total += 1;
    snprintf(out, out_size, "OK OBS %s", sid);
}

void cmd_inc(Store *s, UndoStack *u, char *tokens[], int count, char *out,
             size_t out_size) {
    if (!check_arity(count, 4)) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    const char *sid = tokens[1];
    if (!valid_id(sid)) {
        snprintf(out, out_size, "ERR BADID");
        return;
    }
    Segment *seg = store_get(s, sid);
    if (seg == NULL) {
        snprintf(out, out_size, "ERR NOID");
        return;
    }
    int hour = 0;
    int severity = 0;
    if (!parse_bounded(tokens[2], 0, 23, &hour) ||
        !parse_bounded(tokens[3], 1, 5, &severity)) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (seg->inc_count >= MAX_INCIDENTS) {
        snprintf(out, out_size, "ERR CAP");
        return;
    }
    if (!undo_push(u, s)) {
        snprintf(out, out_size, "ERR CAP");
        return;
    }
    seg = store_get(s, sid);
    seg->incidents[seg->inc_count].hour = hour;
    seg->incidents[seg->inc_count].severity = severity;
    seg->inc_count += 1;
    s->inc_total += 1;
    snprintf(out, out_size, "OK INC %s", sid);
}
