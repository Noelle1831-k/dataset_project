#include "app.hpp"

static bool limit_for(const std::string &field, int &lo, int &hi)
{
    if (field == "pitch") {
        lo = PITCH_MIN;
        hi = PITCH_MAX;
        return true;
    }
    if (field == "dur") {
        lo = DUR_MIN;
        hi = DUR_MAX;
        return true;
    }
    if (field == "vel") {
        lo = VEL_MIN;
        hi = VEL_MAX;
        return true;
    }
    return false;
}

std::string mut_add(Store &st, History &hist, const std::string &sid, const std::string &pitch_tok,
                    const std::string &dur_tok, const std::string &vel_tok)
{
    if (!valid_id(sid)) {
        return "ERR SYNTAX";
    }
    int pitch = 0;
    int dur = 0;
    int vel = 0;
    if (!parse_int(pitch_tok, pitch) || !parse_int(dur_tok, dur) || !parse_int(vel_tok, vel)) {
        return "ERR SYNTAX";
    }
    if (pitch < PITCH_MIN || pitch > PITCH_MAX) {
        return "ERR RANGE";
    }
    if (dur < DUR_MIN || dur > DUR_MAX || vel < VEL_MIN || vel > VEL_MAX) {
        return "ERR RANGE";
    }
    if (store_find(st, sid) >= 0) {
        return "ERR DUP_ID";
    }
    Note note;
    note.id = sid;
    note.pitch = pitch;
    note.dur = dur;
    note.vel = vel;
    int pos = store_append(st, note);
    if (pos < 0) {
        return "ERR CAPACITY";
    }
    Op op;
    op.kind = 1;
    op.sid = sid;
    op.field = "";
    op.old_v = 0;
    op.new_v = 0;
    op.pos = pos;
    op.note = note;
    op.has_note = false;
    op.style_idx = 0;
    history_record(hist, op);
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d", pos);
    return "OK ADD " + sid + " " + buf;
}

std::string mut_set(Store &st, History &hist, const std::string &sid, const std::string &field_tok,
                    const std::string &value_tok)
{
    if (!valid_id(sid)) {
        return "ERR SYNTAX";
    }
    std::string field = upper(field_tok);
    if (field != "PITCH" && field != "DUR" && field != "VEL") {
        return "ERR FIELD";
    }
    std::string low_field = field == "PITCH" ? "pitch" : (field == "DUR" ? "dur" : "vel");
    int value = 0;
    if (!parse_int(value_tok, value)) {
        return "ERR SYNTAX";
    }
    int lo = 0;
    int hi = 0;
    limit_for(low_field, lo, hi);
    if (value < lo || value > hi) {
        return "ERR RANGE";
    }
    int idx = store_find(st, sid);
    if (idx < 0) {
        return "ERR NO_ID";
    }
    Note &ev = st.events[static_cast<size_t>(idx)];
    int old_value = low_field == "pitch" ? ev.pitch : (low_field == "dur" ? ev.dur : ev.vel);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%d", value);
    if (old_value == value) {
        return "OK SET " + sid + " " + low_field + " " + buf;
    }
    if (low_field == "pitch") {
        ev.pitch = value;
    } else if (low_field == "dur") {
        ev.dur = value;
    } else {
        ev.vel = value;
    }
    Op op;
    op.kind = 3;
    op.sid = sid;
    op.field = low_field;
    op.old_v = old_value;
    op.new_v = value;
    op.pos = -1;
    op.has_note = false;
    op.style_idx = 0;
    history_record(hist, op);
    return "OK SET " + sid + " " + low_field + " " + buf;
}

std::string mut_del(Store &st, History &hist, const std::string &sid)
{
    if (!valid_id(sid)) {
        return "ERR SYNTAX";
    }
    int idx = store_find(st, sid);
    if (idx < 0) {
        return "ERR NO_ID";
    }
    Note note = st.events[static_cast<size_t>(idx)];
    store_remove(st, idx);
    Op op;
    op.kind = 4;
    op.sid = sid;
    op.field = "";
    op.old_v = 0;
    op.new_v = 0;
    op.pos = idx;
    op.note = note;
    op.has_note = true;
    op.style_idx = 0;
    history_record(hist, op);
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d", idx);
    return "OK DEL " + sid + " " + buf;
}

std::string mut_copy(Store &st, History &hist, const std::string &sid, const std::string &new_id)
{
    if (!valid_id(sid) || !valid_id(new_id)) {
        return "ERR SYNTAX";
    }
    int idx = store_find(st, sid);
    if (idx < 0) {
        return "ERR NO_ID";
    }
    if (store_find(st, new_id) >= 0) {
        return "ERR DUP_ID";
    }
    Note src = st.events[static_cast<size_t>(idx)];
    src.id = new_id;
    int pos = store_append(st, src);
    if (pos < 0) {
        return "ERR CAPACITY";
    }
    Op op;
    op.kind = 2;
    op.sid = new_id;
    op.field = "";
    op.old_v = 0;
    op.new_v = 0;
    op.pos = pos;
    op.note = src;
    op.has_note = false;
    op.style_idx = 0;
    history_record(hist, op);
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d", pos);
    return "OK COPY " + sid + " " + new_id + " " + buf;
}

std::string mut_load(Store &st, History &hist, const std::string &style_tok)
{
    std::string name = upper(style_tok);
    int idx = style_index(name);
    if (idx < 0) {
        return "ERR NO_STYLE";
    }
    Op op;
    op.kind = 5;
    op.sid = "";
    op.field = "";
    op.old_v = 0;
    op.new_v = 0;
    op.pos = -1;
    op.has_note = false;
    op.style_idx = st.style_idx;
    history_record(hist, op);
    st.style_idx = idx;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d", style_tempo(st));
    return "OK STYLE " + name + " " + buf;
}
