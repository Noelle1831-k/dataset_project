#include "app.h"

static void note_from(Note *note, const char *sid, int pitch, int dur, int vel)
{
    strcpy(note->id, sid);
    note->pitch = pitch;
    note->dur = dur;
    note->vel = vel;
}

static void base_op(Op *op, int kind, const char *sid)
{
    op->kind = kind;
    strcpy(op->sid, sid);
    op->field[0] = '\0';
    op->old_v = 0;
    op->new_v = 0;
    op->pos = -1;
    op->has_note = 0;
    op->style_idx = 0;
}

int mut_add(Store *st, History *hist, const char *sid, const char *pitch_tok, const char *dur_tok,
            const char *vel_tok, char *out, int cap)
{
    Note note;
    Op op;
    int pitch = 0;
    int dur = 0;
    int vel = 0;
    int pos;
    if (!valid_id(sid)) {
        sb_add(out, cap, 0, "ERR SYNTAX");
        return -1;
    }
    if (!parse_int(pitch_tok, &pitch) || !parse_int(dur_tok, &dur) || !parse_int(vel_tok, &vel)) {
        sb_add(out, cap, 0, "ERR SYNTAX");
        return -1;
    }
    if (pitch < PITCH_MIN || pitch > PITCH_MAX) {
        sb_add(out, cap, 0, "ERR RANGE");
        return -1;
    }
    if (dur < DUR_MIN || dur > DUR_MAX || vel < VEL_MIN || vel > VEL_MAX) {
        sb_add(out, cap, 0, "ERR RANGE");
        return -1;
    }
    if (store_find(st, sid) >= 0) {
        sb_add(out, cap, 0, "ERR DUP_ID");
        return -1;
    }
    note_from(&note, sid, pitch, dur, vel);
    pos = store_append(st, &note);
    if (pos < 0) {
        sb_add(out, cap, 0, "ERR CAPACITY");
        return -1;
    }
    base_op(&op, 1, sid);
    op.pos = pos;
    op.note = note;
    history_record(hist, &op);
    sb_add(out, cap, 0, "OK ADD %s %d", sid, pos);
    return 0;
}

int mut_set(Store *st, History *hist, const char *sid, const char *field_tok, const char *value_tok,
            char *out, int cap)
{
    char field[8];
    const char *low_field = NULL;
    int value = 0;
    int lo = 0;
    int hi = 0;
    int idx;
    int old_value;
    Op op;
    if (!valid_id(sid)) {
        sb_add(out, cap, 0, "ERR SYNTAX");
        return -1;
    }
    upper_copy(field_tok, field, 8);
    if (strcmp(field, "PITCH") == 0) {
        low_field = "pitch";
        lo = PITCH_MIN;
        hi = PITCH_MAX;
    } else if (strcmp(field, "DUR") == 0) {
        low_field = "dur";
        lo = DUR_MIN;
        hi = DUR_MAX;
    } else if (strcmp(field, "VEL") == 0) {
        low_field = "vel";
        lo = VEL_MIN;
        hi = VEL_MAX;
    } else {
        sb_add(out, cap, 0, "ERR FIELD");
        return -1;
    }
    if (!parse_int(value_tok, &value)) {
        sb_add(out, cap, 0, "ERR SYNTAX");
        return -1;
    }
    if (value < lo || value > hi) {
        sb_add(out, cap, 0, "ERR RANGE");
        return -1;
    }
    idx = store_find(st, sid);
    if (idx < 0) {
        sb_add(out, cap, 0, "ERR NO_ID");
        return -1;
    }
    if (strcmp(low_field, "pitch") == 0) {
        old_value = st->events[idx].pitch;
    } else if (strcmp(low_field, "dur") == 0) {
        old_value = st->events[idx].dur;
    } else {
        old_value = st->events[idx].vel;
    }
    if (old_value != value) {
        if (strcmp(low_field, "pitch") == 0) {
            st->events[idx].pitch = value;
        } else if (strcmp(low_field, "dur") == 0) {
            st->events[idx].dur = value;
        } else {
            st->events[idx].vel = value;
        }
        base_op(&op, 3, sid);
        strcpy(op.field, low_field);
        op.old_v = old_value;
        op.new_v = value;
        history_record(hist, &op);
    }
    sb_add(out, cap, 0, "OK SET %s %s %d", sid, low_field, value);
    return 0;
}

int mut_del(Store *st, History *hist, const char *sid, char *out, int cap)
{
    int idx;
    Op op;
    if (!valid_id(sid)) {
        sb_add(out, cap, 0, "ERR SYNTAX");
        return -1;
    }
    idx = store_find(st, sid);
    if (idx < 0) {
        sb_add(out, cap, 0, "ERR NO_ID");
        return -1;
    }
    base_op(&op, 4, sid);
    op.pos = idx;
    op.note = st->events[idx];
    op.has_note = 1;
    store_remove(st, idx);
    history_record(hist, &op);
    sb_add(out, cap, 0, "OK DEL %s %d", sid, idx);
    return 0;
}

int mut_copy(Store *st, History *hist, const char *sid, const char *new_id, char *out, int cap)
{
    Note src;
    Op op;
    int idx;
    int pos;
    if (!valid_id(sid) || !valid_id(new_id)) {
        sb_add(out, cap, 0, "ERR SYNTAX");
        return -1;
    }
    idx = store_find(st, sid);
    if (idx < 0) {
        sb_add(out, cap, 0, "ERR NO_ID");
        return -1;
    }
    if (store_find(st, new_id) >= 0) {
        sb_add(out, cap, 0, "ERR DUP_ID");
        return -1;
    }
    src = st->events[idx];
    strcpy(src.id, new_id);
    pos = store_append(st, &src);
    if (pos < 0) {
        sb_add(out, cap, 0, "ERR CAPACITY");
        return -1;
    }
    base_op(&op, 2, new_id);
    op.pos = pos;
    op.note = src;
    history_record(hist, &op);
    sb_add(out, cap, 0, "OK COPY %s %s %d", sid, new_id, pos);
    return 0;
}

int mut_load(Store *st, History *hist, const char *style_tok, char *out, int cap)
{
    char name[MAX_ID];
    Op op;
    int idx;
    upper_copy(style_tok, name, MAX_ID);
    idx = style_index(name);
    if (idx < 0) {
        sb_add(out, cap, 0, "ERR NO_STYLE");
        return -1;
    }
    base_op(&op, 5, "");
    op.style_idx = st->style_idx;
    history_record(hist, &op);
    st->style_idx = idx;
    sb_add(out, cap, 0, "OK STYLE %s %d", name, style_tempo(st));
    return 0;
}
