#include "common.h"

static bool allowed_field(const char *key) {
    return strcmp(key, "bpm") == 0 || strcmp(key, "duration") == 0 ||
           strcmp(key, "style") == 0 || strcmp(key, "color") == 0 ||
           strcmp(key, "zoom") == 0;
}

static StatusCode decode_fields(const TokenList *tokens, int start,
                                KvList *out) {
    StatusCode status = lex_parse_kv_list(tokens, start, out);
    if (status != ST_OK) return status;
    if (out->count == 0) return ST_BAD_ARG;
    for (int index = 0; index < out->count; ++index) {
        if (!allowed_field(out->keys[index])) return ST_BAD_ARG;
    }
    return ST_OK;
}

static const char *field_value(const KvList *values, const char *key) {
    int index = lex_kv_index(values, key);
    return index < 0 ? NULL : values->values[index];
}

StatusCode ops_register(const TokenList *tokens, Registry *reg,
                        Journal *journal, char *out, size_t out_size) {
    if (tokens->count < 2 || !lex_valid_id(tokens->items[1])) return ST_BAD_ARG;
    const char *track_id = tokens->items[1];
    if (reg_find(reg, track_id) != NULL) return ST_DUPLICATE;
    KvList values;
    StatusCode status = decode_fields(tokens, 2, &values);
    if (status != ST_OK) return status;
    const char *bpm_text = field_value(&values, "bpm");
    const char *duration_text = field_value(&values, "duration");
    const char *style = field_value(&values, "style");
    const char *color = field_value(&values, "color");
    const char *zoom_text = field_value(&values, "zoom");
    if (bpm_text == NULL || duration_text == NULL || style == NULL ||
        color == NULL) {
        return ST_BAD_ARG;
    }
    i64 bpm = 0;
    i64 duration = 0;
    i64 zoom = 100;
    status = lex_int(bpm_text, 40, 240, &bpm);
    if (status != ST_OK) return status;
    status = lex_int(duration_text, 1000, 600000, &duration);
    if (status != ST_OK) return status;
    if (zoom_text != NULL) {
        status = lex_int(zoom_text, 50, 200, &zoom);
        if (status != ST_OK) return status;
    }
    Track track;
    status = dom_make_track(track_id, bpm, duration, style, color, zoom, &track);
    if (status != ST_OK) return status;
    if (!jrn_capture(journal, reg)) return ST_UNKNOWN;
    if (!reg_add(reg, &track)) return ST_UNKNOWN;
    snprintf(out, out_size, "OK REGISTER id=%s", track.id);
    return ST_OK;
}

StatusCode ops_update(const TokenList *tokens, Registry *reg,
                      Journal *journal, char *out, size_t out_size) {
    if (tokens->count < 3 || !lex_valid_id(tokens->items[1])) return ST_BAD_ARG;
    const Track *found = reg_find(reg, tokens->items[1]);
    if (found == NULL) return ST_NOT_FOUND;
    KvList values;
    StatusCode status = decode_fields(tokens, 2, &values);
    if (status != ST_OK) return status;
    Track updated = *found;
    const char *text = NULL;
    i64 number = 0;
    if ((text = field_value(&values, "bpm")) != NULL) {
        status = lex_int(text, 40, 240, &number);
        if (status != ST_OK) return status;
        updated.bpm = number;
    }
    if ((text = field_value(&values, "duration")) != NULL) {
        status = lex_int(text, 1000, 600000, &number);
        if (status != ST_OK) return status;
        updated.duration = number;
    }
    if ((text = field_value(&values, "zoom")) != NULL) {
        status = lex_int(text, 50, 200, &number);
        if (status != ST_OK) return status;
        updated.zoom = number;
    }
    if ((text = field_value(&values, "style")) != NULL) {
        snprintf(updated.style, sizeof(updated.style), "%s", text);
    }
    if ((text = field_value(&values, "color")) != NULL) {
        snprintf(updated.color, sizeof(updated.color), "%s", text);
    }
    Track checked;
    status = dom_make_track(updated.id, updated.bpm, updated.duration,
                            updated.style, updated.color, updated.zoom, &checked);
    if (status != ST_OK) return status;
    if (!jrn_capture(journal, reg)) return ST_UNKNOWN;
    if (!reg_put(reg, &checked)) return ST_UNKNOWN;
    snprintf(out, out_size, "OK UPDATE id=%s changes=%d", checked.id,
             values.count);
    return ST_OK;
}

StatusCode ops_remove(const TokenList *tokens, Registry *reg,
                      Journal *journal, char *out, size_t out_size) {
    if (tokens->count != 2 || !lex_valid_id(tokens->items[1])) return ST_BAD_ARG;
    const char *track_id = tokens->items[1];
    if (reg_find(reg, track_id) == NULL) return ST_NOT_FOUND;
    if (!jrn_capture(journal, reg)) return ST_UNKNOWN;
    if (!reg_remove(reg, track_id)) return ST_UNKNOWN;
    snprintf(out, out_size, "OK REMOVE id=%s", track_id);
    return ST_OK;
}

StatusCode ops_rollback(const TokenList *tokens, Registry *reg,
                        Journal *journal, char *out, size_t out_size) {
    if (tokens->count != 2) return ST_BAD_ARG;
    i64 steps = 0;
    StatusCode status = lex_int(tokens->items[1], 1, 100000, &steps);
    if (status != ST_OK) return status;
    int remaining = jrn_rollback(journal, reg, steps);
    if (remaining < 0) return ST_DEPTH;
    snprintf(out, out_size, "OK ROLLBACK steps=%" PRId64 " remaining=%d",
             steps, remaining);
    return ST_OK;
}
