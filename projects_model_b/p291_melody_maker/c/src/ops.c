#include "common.h"

static Track *ops_require(Registry *reg, const char *id, StatusCode *status) {
    Track *track = reg_get(reg, id);
    if (track == NULL) {
        *status = ST_NOT_FOUND;
        return NULL;
    }
    *status = ST_OK;
    return track;
}

StatusCode ops_register(Registry *reg, const ParsedLine *line) {
    char id[ID_CAP];
    StatusCode status = lex_parse_id(line, id, sizeof(id));
    if (status != ST_OK) return status;
    const char *style = lex_value(line, "style");
    const char *instrument = lex_value(line, "instrument");
    if (style == NULL || instrument == NULL) return ST_SYNTAX;
    int64_t tempo = 0;
    status = lex_parse_int(line, "tempo", false, 120, 40, 240, &tempo);
    if (status != ST_OK) return status;
    Track track;
    status = dom_build_track(id, style, instrument, tempo, &track);
    if (status != ST_OK) return status;
    if (reg_exists(reg, id)) return ST_EXISTS;
    if (!reg_create(reg, &track)) return ST_LIMIT;
    printf("OK REGISTERED id=%s style=%s instrument=%s tempo=%d\n",
           id, track.style, track.instrument, track.tempo);
    return ST_OK;
}

StatusCode ops_append(Registry *reg, const ParsedLine *line) {
    char id[ID_CAP];
    StatusCode status = lex_parse_id(line, id, sizeof(id));
    if (status != ST_OK) return status;
    Track *track = ops_require(reg, id, &status);
    if (track == NULL) return status;
    const char *note_text = lex_value(line, "note");
    if (note_text == NULL) return ST_SYNTAX;
    int64_t dur = 0;
    int64_t vel = 0;
    status = lex_parse_int(line, "dur", true, 0, 1, 8, &dur);
    if (status != ST_OK) return status;
    status = lex_parse_int(line, "vel", true, 0, 1, 127, &vel);
    if (status != ST_OK) return status;
    Note note;
    status = dom_build_note(note_text, (int)dur, (int)vel, &note);
    if (status != ST_OK) return status;
    if (track->note_count >= MAX_NOTES) return ST_LIMIT;
    jrn_capture(track);
    track->notes[track->note_count] = note;
    track->note_count += 1;
    printf("OK APPENDED id=%s index=%d note=%s midi=%d dur=%d vel=%d beats=%" PRId64 "\n",
           id, track->note_count, note.name, note.midi, note.dur, note.vel,
           dom_beats(track));
    return ST_OK;
}

StatusCode ops_update(Registry *reg, const ParsedLine *line) {
    char id[ID_CAP];
    StatusCode status = lex_parse_id(line, id, sizeof(id));
    if (status != ST_OK) return status;
    Track *track = ops_require(reg, id, &status);
    if (track == NULL) return status;
    int64_t index = 0;
    status = lex_parse_int(line, "index", true, 0, 1, track->note_count, &index);
    if (status != ST_OK) return status;
    bool has_dur = lex_has(line, "dur");
    bool has_vel = lex_has(line, "vel");
    if (!has_dur && !has_vel) return ST_SYNTAX;
    int64_t dur = 0;
    int64_t vel = 0;
    if (has_dur) {
        status = lex_parse_int(line, "dur", false, 0, 1, 8, &dur);
        if (status != ST_OK) return status;
    }
    if (has_vel) {
        status = lex_parse_int(line, "vel", false, 0, 1, 127, &vel);
        if (status != ST_OK) return status;
    }
    Note *note = &track->notes[index - 1];
    jrn_capture(track);
    if (has_dur) note->dur = (int)dur;
    if (has_vel) note->vel = (int)vel;
    printf("OK UPDATED id=%s index=%" PRId64 " dur=%d vel=%d beats=%" PRId64 "\n",
           id, index, note->dur, note->vel, dom_beats(track));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, const ParsedLine *line) {
    char id[ID_CAP];
    StatusCode status = lex_parse_id(line, id, sizeof(id));
    if (status != ST_OK) return status;
    Track *track = ops_require(reg, id, &status);
    if (track == NULL) return status;
    bool use_all = lex_has(line, "all");
    bool has_index = lex_has(line, "index");
    if (use_all == has_index) return ST_SYNTAX;
    int64_t index = 0;
    if (use_all) {
        if (strcmp(lex_value(line, "all"), "1") != 0) return ST_BAD_ARG;
    } else {
        status = lex_parse_int(line, "index", true, 0, 1, track->note_count, &index);
        if (status != ST_OK) return status;
    }
    jrn_capture(track);
    if (use_all) {
        track->note_count = 0;
        printf("OK REMOVED id=%s all notes=0\n", id);
        return ST_OK;
    }
    if (track->note_count > (int)index) {
        memmove(&track->notes[index - 1], &track->notes[index],
                (size_t)(track->note_count - (int)index) * sizeof(Note));
    }
    track->note_count -= 1;
    printf("OK REMOVED id=%s index=%" PRId64 " notes=%d\n", id, index, track->note_count);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, const ParsedLine *line) {
    char id[ID_CAP];
    StatusCode status = lex_parse_id(line, id, sizeof(id));
    if (status != ST_OK) return status;
    Track *track = ops_require(reg, id, &status);
    if (track == NULL) return status;
    Track restored;
    if (!jrn_rollback(id, &restored)) return ST_EMPTY;
    reg_replace(reg, &restored);
    printf("OK ROLLBACK id=%s notes=%d beats=%" PRId64 "\n",
           id, restored.note_count, dom_beats(&restored));
    return ST_OK;
}
