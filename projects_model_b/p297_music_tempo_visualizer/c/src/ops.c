#include "common.h"

bool ops_load(OperationEngine *engine, const Args *args, char *output, size_t cap,
              StatusCode *status) {
    const char *id = lex_arg(args, "id");
    const char *bpm_text = lex_arg(args, "bpm");
    const char *bars_text = lex_arg(args, "bars");
    const char *style = lex_arg(args, "style");
    int64_t base = 0;
    int64_t bars = 0;
    Track track;
    if (!lex_is_track_id(id)) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (!lex_parse_int(bpm_text, 40, 240, &base, status) ||
        !lex_parse_int(bars_text, 4, 32, &bars, status)) {
        return false;
    }
    if (!dom_valid_style(style)) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (!dom_create_track(id, base, (int)bars, style, &track)) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (!reg_add(engine->reg, &track)) {
        dom_free_track(&track);
        *status = ST_DUPLICATE;
        return false;
    }
    snprintf(output, cap, "LOAD id=%s bars=%" PRId64 " base=%" PRId64 " style=%s",
             id, bars, base, style);
    *status = ST_OK;
    return true;
}

bool ops_set(OperationEngine *engine, const Args *args, char *output, size_t cap,
             StatusCode *status) {
    const char *id = lex_arg(args, "id");
    const char *bar_text = lex_arg(args, "bar");
    const char *bpm_text = lex_arg(args, "bpm");
    Track *track = reg_find(engine->reg, id);
    int64_t bar = 0;
    int64_t tempo = 0;
    int64_t old_value = 0;
    if (track == NULL) {
        *status = ST_NOT_FOUND;
        return false;
    }
    if (!lex_parse_int(bar_text, 0, 31, &bar, status) ||
        !lex_parse_int(bpm_text, 20, 300, &tempo, status)) {
        return false;
    }
    if (bar >= track->bars) {
        *status = ST_BAD_ARG;
        return false;
    }
    old_value = track->values[bar];
    track->values[bar] = tempo;
    jrn_record(engine->jrn, track->id, (int)bar, old_value);
    snprintf(output, cap,
             "SET id=%s bar=%" PRId64 " old=%" PRId64 " new=%" PRId64,
             track->id, bar, old_value, tempo);
    *status = ST_OK;
    return true;
}

bool ops_rollback(OperationEngine *engine, const Args *args, char *output, size_t cap,
                  StatusCode *status) {
    const char *id = lex_arg(args, "id");
    Track *track = reg_find(engine->reg, id);
    int bar = 0;
    int64_t value = 0;
    if (track == NULL) {
        *status = ST_NOT_FOUND;
        return false;
    }
    if (!jrn_pop(engine->jrn, id, &bar, &value)) {
        *status = ST_EMPTY;
        return false;
    }
    track->values[bar] = value;
    snprintf(output, cap, "ROLLBACK id=%s bar=%d bpm=%" PRId64,
             track->id, bar, value);
    *status = ST_OK;
    return true;
}
